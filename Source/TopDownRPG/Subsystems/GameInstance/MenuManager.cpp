// Fill out your copyright notice in the Description page of Project Settings.


#include "Subsystems/GameInstance/MenuManager.h"

#include "Engine/AssetManager.h"
#include "Engine/GameInstance.h"
#include "Engine/StreamableManager.h"
#include "MoviePlayer.h"

void UMenuManager::Initialize(FSubsystemCollectionBase& Collection)
{
    Super::Initialize(Collection);
    FCoreUObjectDelegates::PreLoadMap.AddUObject(this, &UMenuManager::OnPreLoadMap);
}

void UMenuManager::Deinitialize()
{
    FCoreUObjectDelegates::PreLoadMap.RemoveAll(this);
    Super::Deinitialize();
}

bool UMenuManager::MenuTransition(TSoftClassPtr<UMenuBase> Menu, bool bKeepHistory, bool bBlendOutWhileLoading)
{
    if (bInTransition || Menu.IsNull())
    {
        return false;
    }
    if (!bKeepHistory)
    {
        History.Reset();
    }
    History.Add(Menu);
    LoadTopMenu(bBlendOutWhileLoading);
    return true;
}

bool UMenuManager::MenuBack(bool bBlendOutWhileLoading)
{
    if (bInTransition || History.Num() < 2)
    {
        return false;
    }
    History.Pop(); // Drop the current menu
    LoadTopMenu(bBlendOutWhileLoading);
    return true;
}

void UMenuManager::LoadTopMenu(bool bBlendOutWhileLoading)
{
    bInTransition = true;
    bNextMenuLoaded = false;

    if (bBlendOutWhileLoading)
    {
        BlendOutCurrentMenu();
    }

    // Loads the widget class and everything it hard-references
    LoadHandle = UAssetManager::GetStreamableManager().RequestAsyncLoad(
        History.Last().ToSoftObjectPath(),
        FStreamableDelegate::CreateUObject(this, &UMenuManager::OnMenuLoaded));
}

void UMenuManager::BlendOutCurrentMenu()
{
    if (CurrentMenu && !bBlendingOut)
    {
        bBlendingOut = true;
        CurrentMenu->GetOnBlendedOutDelegate().BindUObject(this, &UMenuManager::OnMenuBlendedOut);
        CurrentMenu->BlendOut();
    }
}

void UMenuManager::OnMenuLoaded()
{
    if (!History.Last().Get())
    {
        UE_LOG(LogTemp, Warning, TEXT("Menu failed to load"));
        bInTransition = false;
        return;
    }

    bNextMenuLoaded = true;
    BlendOutCurrentMenu(); // Does nothing if already blending out
    TryShowNextMenu();
}

void UMenuManager::OnMenuBlendedOut()
{
    bBlendingOut = false;
    CurrentMenu = nullptr;
    TryShowNextMenu();
}

void UMenuManager::TryShowNextMenu()
{
    // Wait for both: next menu loaded, previous menu gone
    if (!bNextMenuLoaded || CurrentMenu)
    {
        return;
    }

    bNextMenuLoaded = false;
    bInTransition = false;

    CurrentMenu = CreateWidget<UMenuBase>(GetGameInstance(), History.Last().Get());
    if (CurrentMenu)
    {
        CurrentMenu->AddToViewport();
        CurrentMenu->BlendIn();
    }
}

void UMenuManager::OnPreLoadMap(const FString& MapName)
{
    // Menus don't survive a level change, so start clean
    if (LoadHandle.IsValid())
    {
        LoadHandle->CancelHandle();
        LoadHandle.Reset();
    }
    if (CurrentMenu)
    {
        CurrentMenu->GetOnBlendedOutDelegate().Unbind();
        CurrentMenu = nullptr;
    }
    bInTransition = false;
    bNextMenuLoaded = false;
    bBlendingOut = false;
    History.Reset();

    SetupLoadingScreen(); // The engine plays it on its own when a map loads
}

void UMenuManager::ShowLoadingScreen()
{
    // Already playing during a map load, and the engine will hide it
    if (!GetMoviePlayer()->IsMovieCurrentlyPlaying())
    {
        SetupLoadingScreen();
        bLoadingScreenShown = GetMoviePlayer()->PlayMovie();
    }
}

void UMenuManager::HideLoadingScreen()
{
    if (bLoadingScreenShown)
    {
        bLoadingScreenShown = false;
        GetMoviePlayer()->WaitForMovieToFinish(); // Doesn't wait, the screen is set to auto complete
    }
}

void UMenuManager::SetupLoadingScreen()
{
    if (!LoadingScreenClass)
    {
        return;
    }

    if (UUserWidget* Widget = CreateWidget<UUserWidget>(GetGameInstance(), LoadingScreenClass))
    {
        FLoadingScreenAttributes Screen;
        Screen.bAutoCompleteWhenLoadingCompletes = true;
        Screen.WidgetLoadingScreen = Widget->TakeWidget(); // The Slate widget inside the UMG one
        GetMoviePlayer()->SetupLoadingScreen(Screen);
    }
}