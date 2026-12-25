// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "RPGLocationDataAsset.generated.h"

UCLASS(BlueprintType)
class TOPDOWNRPG_API URPGLocationDataAsset : public UDataAsset
{
	GENERATED_BODY()

public:

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Location")
	TArray<TSoftObjectPtr<UWorld>> Levels;
};
