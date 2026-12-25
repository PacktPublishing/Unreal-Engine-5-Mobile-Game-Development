// Fill out your copyright notice in the Description page of Project Settings.


#include "Subsystems/GameInstance/RPGSaveSubsystem.h"

#include "DeveloperSettings/RPGDeveloperSettings.h"
#include "Engine/GameInstance.h"
#include "Engine/World.h"
#include "Kismet/GameplayStatics.h"
#include "SaveGames/RPGSaveGame.h"
#include "Sound/SoundClass.h"
#include "Sound/SoundMix.h"
#include "UserSettings/RPGSettings.h"

void URPGSaveSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);

	// Returns null if the slot doesn't exist
	CurrentSave = Cast<URPGSaveGame>(UGameplayStatics::LoadGameFromSlot(TEXT("RPGSave"), 0));
	if (!CurrentSave)
	{
		CurrentSave = NewObject<URPGSaveGame>(this);
	}

	// Audio needs a world, and there isn't one yet
	FWorldDelegates::OnWorldInitializedActors.AddUObject(this, &URPGSaveSubsystem::OnWorldInitialized);
}

void URPGSaveSubsystem::Deinitialize()
{
	FWorldDelegates::OnWorldInitializedActors.RemoveAll(this);
	if (URPGSettings* Settings = Cast<URPGSettings>(UGameUserSettings::GetGameUserSettings()))
	{
		Settings->OnVolumeChanged.RemoveAll(this);
	}

	Super::Deinitialize();
}

bool URPGSaveSubsystem::SaveGame()
{
	return UGameplayStatics::SaveGameToSlot(CurrentSave, TEXT("RPGSave"), 0);
}

void URPGSaveSubsystem::OnWorldInitialized(const FActorsInitializedParams& Params)
{
	if (!Params.World || Params.World->GetGameInstance() != GetGameInstance())
	{
		return;
	}

	// Once is enough: the sound mix belongs to the audio device and survives level changes
	FWorldDelegates::OnWorldInitializedActors.RemoveAll(this);

	URPGSettings* Settings = Cast<URPGSettings>(UGameUserSettings::GetGameUserSettings());
	if (!Settings)
	{
		UE_LOG(LogTemp, Warning, TEXT("GameUserSettingsClassName is not RPGSettings, volume won't be applied"));
		return;
	}
	Settings->OnVolumeChanged.AddUObject(this, &URPGSaveSubsystem::ApplyVolume);

	ApplyVolume();
	UGameplayStatics::PushSoundMixModifier(this, GetDefault<URPGDeveloperSettings>()->VolumeSoundMix.LoadSynchronous());
}

void URPGSaveSubsystem::ApplyVolume()
{
	const URPGSettings* Settings = Cast<URPGSettings>(UGameUserSettings::GetGameUserSettings());
	if (!Settings)
	{
		return;
	}

	const URPGDeveloperSettings* Audio = GetDefault<URPGDeveloperSettings>();
	USoundMix* Mix = Audio->VolumeSoundMix.LoadSynchronous();

	UGameplayStatics::SetSoundMixClassOverride(this, Mix, Audio->GeneralSoundClass.LoadSynchronous(), Settings->GlobalVolume, 1.0f, 0.0f);
	UGameplayStatics::SetSoundMixClassOverride(this, Mix, Audio->MusicSoundClass.LoadSynchronous(), Settings->MusicVolume, 1.0f, 0.0f);
	UGameplayStatics::SetSoundMixClassOverride(this, Mix, Audio->SFXSoundClass.LoadSynchronous(), Settings->SoundVolume, 1.0f, 0.0f);
}
