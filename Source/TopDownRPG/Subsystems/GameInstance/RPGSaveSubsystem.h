// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "RPGSaveSubsystem.generated.h"

class URPGSaveGame;
struct FActorsInitializedParams;

UCLASS()
class TOPDOWNRPG_API URPGSaveSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;
	virtual void Deinitialize() override;

	UFUNCTION(BlueprintPure, Category = "Save")
	URPGSaveGame* GetSaveGame() const { return CurrentSave; }

	// Writes the current save to disk. Returns false if it failed
	UFUNCTION(BlueprintCallable, Category = "Save")
	bool SaveGame();

private:
	void OnWorldInitialized(const FActorsInitializedParams& Params);

	void ApplyVolume();

	UPROPERTY(Transient)
	TObjectPtr<URPGSaveGame> CurrentSave;
};
