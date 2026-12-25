// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "Widgets/Menus/MenuBase.h"
#include "MenuManager.generated.h"

struct FStreamableHandle;

UCLASS()
class TOPDOWNRPG_API UMenuManager : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;
	virtual void Deinitialize() override;

	// Returns false if a transition is already running
	UFUNCTION(BlueprintCallable, Category = "Menu")
	bool MenuTransition(TSoftClassPtr<UMenuBase> Menu, bool bKeepHistory, bool bBlendOutWhileLoading = true);

	// Returns false if a transition is running or there is nothing to go back to
	UFUNCTION(BlueprintCallable, Category = "Menu")
	bool MenuBack(bool bBlendOutWhileLoading = true);

	// Shown while a level loads. Leave empty for no loading screen
	UPROPERTY(BlueprintReadWrite, Category = "Menu")
	TSubclassOf<UUserWidget> LoadingScreenClass;

	// For blocking loads that don't change the map, call HideLoadingScreen when the load is done.
	// Map changes show and hide it on their own
	void ShowLoadingScreen();

	// Does nothing if ShowLoadingScreen didn't show it
	void HideLoadingScreen();

private:
	
	void LoadTopMenu(bool bBlendOutWhileLoading);
	
	void BlendOutCurrentMenu();
	
	void OnMenuLoaded();
	
	void OnMenuBlendedOut();
	
	void TryShowNextMenu();
	
	void OnPreLoadMap(const FString& MapName);

	void SetupLoadingScreen();

	UPROPERTY(Transient)
	TObjectPtr<UMenuBase> CurrentMenu;

	TArray<TSoftClassPtr<UMenuBase>> History; // Last element is the current menu
	
	TSharedPtr<FStreamableHandle> LoadHandle;
	
	bool bInTransition = false;
	bool bNextMenuLoaded = false;
	bool bBlendingOut = false;
	bool bLoadingScreenShown = false;
};