// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameUserSettings.h"
#include "RPGSettings.generated.h"

UCLASS()
class TOPDOWNRPG_API URPGSettings : public UGameUserSettings
{
	GENERATED_BODY()

public:
	// Use the setters to change volumes, so that OnVolumeChanged fires
	UPROPERTY(Config, BlueprintReadWrite, BlueprintSetter = SetGlobalVolume, Category = "Audio")
	float GlobalVolume = 1.0f;

	UPROPERTY(Config, BlueprintReadWrite, BlueprintSetter = SetMusicVolume, Category = "Audio")
	float MusicVolume = 1.0f;

	UPROPERTY(Config, BlueprintReadWrite, BlueprintSetter = SetSoundVolume, Category = "Audio")
	float SoundVolume = 1.0f;

	UFUNCTION(BlueprintSetter)
	void SetGlobalVolume(float Volume);

	UFUNCTION(BlueprintSetter)
	void SetMusicVolume(float Volume);

	UFUNCTION(BlueprintSetter)
	void SetSoundVolume(float Volume);

	FSimpleMulticastDelegate OnVolumeChanged;
};
