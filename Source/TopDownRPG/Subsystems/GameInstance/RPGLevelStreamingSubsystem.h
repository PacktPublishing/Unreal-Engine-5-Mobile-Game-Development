// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "RPGLevelStreamingSubsystem.generated.h"

class ULevelStreaming;
class URPGLocationDataAsset;

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnLocationReady);

UCLASS()
class TOPDOWNRPG_API URPGLevelStreamingSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	// Loads the location in background, then swaps the current one with it in a single frame.
	// The first location has nothing to swap with, so it blocks behind the loading screen instead.
	// It's ready when this returns, or right after the world begins play if called from BeginPlay.
	// Returns false if another location is still loading or the location has missing levels
	UFUNCTION(BlueprintCallable, Category = "Level Streaming")
	bool LoadLocationAsync(const URPGLocationDataAsset* Location);

	// Null until the first location is loaded. While the next one is loading, it's still the old one
	UFUNCTION(BlueprintPure, Category = "Level Streaming")
	const URPGLocationDataAsset* GetCurrentLocation() const;

	// True if any location is loaded or loading
	UFUNCTION(BlueprintPure, Category = "Level Streaming")
	bool HasLocationLoadedOrPending() const;

	// Fires in the same frame the locations are swapped. Teleport the player here
	UPROPERTY(BlueprintAssignable, Category = "Level Streaming")
	FOnLocationReady OnLocationReady;

private:
	bool IsLocationPending() const;

	void LoadFirstLocation();

	UFUNCTION()
	void OnLevelLoaded();

	void SwapLocations();

	UPROPERTY(Transient)
	TObjectPtr<const URPGLocationDataAsset> CurrentLocation;

	UPROPERTY(Transient)
	TObjectPtr<const URPGLocationDataAsset> NextLocation;

	// Weak, because streaming levels belong to the world and die with it
	TArray<TWeakObjectPtr<ULevelStreaming>> CurrentLevels;
	TArray<TWeakObjectPtr<ULevelStreaming>> NextLevels;
};
