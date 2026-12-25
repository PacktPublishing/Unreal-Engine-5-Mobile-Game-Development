// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DeveloperSettings.h"
#include "RPGDeveloperSettings.generated.h"

class USoundClass;
class USoundMix;

UCLASS(Config = Game, DefaultConfig, meta = (DisplayName = "RPG"))
class TOPDOWNRPG_API URPGDeveloperSettings : public UDeveloperSettings
{
	GENERATED_BODY()

public:
	virtual FName GetCategoryName() const override;
	
	UPROPERTY(Config, EditDefaultsOnly, BlueprintReadOnly, Category = "Audio")
	TSoftObjectPtr<USoundMix> VolumeSoundMix;
	
	UPROPERTY(Config, EditDefaultsOnly, BlueprintReadOnly, Category = "Audio")
	TSoftObjectPtr<USoundClass> GeneralSoundClass;

	UPROPERTY(Config, EditDefaultsOnly, BlueprintReadOnly, Category = "Audio")
	TSoftObjectPtr<USoundClass> MusicSoundClass;

	UPROPERTY(Config, EditDefaultsOnly, BlueprintReadOnly, Category = "Audio")
	TSoftObjectPtr<USoundClass> SFXSoundClass;
};
