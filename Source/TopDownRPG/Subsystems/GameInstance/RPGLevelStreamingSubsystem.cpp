// Fill out your copyright notice in the Description page of Project Settings.


#include "Subsystems/GameInstance/RPGLevelStreamingSubsystem.h"

#include "DataAssets/RPGLocationDataAsset.h"
#include "Engine/GameInstance.h"
#include "Engine/LevelStreamingDynamic.h"
#include "Engine/World.h"
#include "Misc/PackageName.h"
#include "Subsystems/GameInstance/MenuManager.h"
#include "TimerManager.h"

bool URPGLevelStreamingSubsystem::LoadLocationAsync(const URPGLocationDataAsset* Location)
{
	if (IsLocationPending() || !Location || Location->Levels.IsEmpty())
	{
		return false;
	}

	// A missing level would never finish loading, so check before starting
	for (const TSoftObjectPtr<UWorld>& Level : Location->Levels)
	{
		if (Level.IsNull() || !FPackageName::DoesPackageExist(Level.GetLongPackageName()))
		{
			UE_LOG(LogTemp, Warning, TEXT("%s has a missing level: %s"), *Location->GetName(), *Level.ToString());
			return false;
		}
	}

	const bool bFirstLocation = !HasLocationLoadedOrPending();

	NextLocation = Location;
	NextLevels.Reset();
	for (const TSoftObjectPtr<UWorld>& Level : Location->Levels)
	{
		ULevelStreamingDynamic::FLoadLevelInstanceParams Params(GetWorld(), Level.GetLongPackageName(), FTransform::Identity);
		Params.bInitiallyVisible = false;

		bool bSuccess = false;
		if (ULevelStreaming* StreamingLevel = ULevelStreamingDynamic::LoadLevelInstance(Params, bSuccess))
		{
			if (!bFirstLocation)
			{
				StreamingLevel->OnLevelLoaded.AddDynamic(this, &URPGLevelStreamingSubsystem::OnLevelLoaded);
			}
			NextLevels.Add(StreamingLevel);
		}
	}
	if (NextLevels.IsEmpty())
	{
		return false;
	}

	if (bFirstLocation)
	{
		if (GetWorld()->HasBegunPlay())
		{
			LoadFirstLocation();
		}
		else
		{
			// Actors added while the world is still beginning play would never get their own BeginPlay
			GetWorld()->OnWorldBeginPlay.AddUObject(this, &URPGLevelStreamingSubsystem::LoadFirstLocation);
		}
	}
	return true;
}

const URPGLocationDataAsset* URPGLevelStreamingSubsystem::GetCurrentLocation() const
{
	// Levels are gone if the persistent map was changed
	return CurrentLevels.Num() > 0 && CurrentLevels[0].IsValid() ? CurrentLocation : nullptr;
}

bool URPGLevelStreamingSubsystem::HasLocationLoadedOrPending() const
{
	return GetCurrentLocation() || IsLocationPending();
}

bool URPGLevelStreamingSubsystem::IsLocationPending() const
{
	return NextLevels.Num() > 0 && NextLevels[0].IsValid();
}

void URPGLevelStreamingSubsystem::LoadFirstLocation()
{
	UMenuManager* MenuManager = GetGameInstance()->GetSubsystem<UMenuManager>();

	MenuManager->ShowLoadingScreen();
	GetWorld()->BlockTillLevelStreamingCompleted();
	SwapLocations();
	MenuManager->HideLoadingScreen();
}

void URPGLevelStreamingSubsystem::OnLevelLoaded()
{
	for (const TWeakObjectPtr<ULevelStreaming>& Level : NextLevels)
	{
		if (!Level.IsValid() || !Level->IsLevelLoaded())
		{
			return;
		}
	}

	// We can be inside the level streaming update here, and flushing it from itself is a crash
	GetWorld()->GetTimerManager().SetTimerForNextTick(this, &URPGLevelStreamingSubsystem::SwapLocations);
}

void URPGLevelStreamingSubsystem::SwapLocations()
{
	// Old off, then new on, all within one frame: no overlap and no gap.
	// Block flags make each level finish in a single update instead of being spread across frames
	for (const TWeakObjectPtr<ULevelStreaming>& Level : CurrentLevels)
	{
		if (Level.IsValid())
		{
			Level->bShouldBlockOnUnload = true;
			Level->SetIsRequestingUnloadAndRemoval(true);
		}
	}
	GetWorld()->FlushLevelStreaming(EFlushLevelStreamingType::Visibility);

	for (const TWeakObjectPtr<ULevelStreaming>& Level : NextLevels)
	{
		if (Level.IsValid())
		{
			Level->bShouldBlockOnLoad = true;
			Level->SetShouldBeVisible(true);
		}
	}
	GetWorld()->FlushLevelStreaming(EFlushLevelStreamingType::Visibility);

	CurrentLocation = NextLocation;
	NextLocation = nullptr;
	CurrentLevels = MoveTemp(NextLevels);
	NextLevels.Reset();
	OnLocationReady.Broadcast();

	// World Partition levels stream their cells around the player, so wait for them after the teleport
	GetWorld()->BlockTillLevelStreamingCompleted();
}
