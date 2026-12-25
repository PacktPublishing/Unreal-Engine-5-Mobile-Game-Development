// Copyright Epic Games, Inc. All Rights Reserved.

#include "TopDownRPGPlayerState.h"
#include "AbilitySystemComponent.h"
#include "GameFramework/Pawn.h"

ATopDownRPGPlayerState::ATopDownRPGPlayerState()
{
	AbilitySystemComponent = CreateDefaultSubobject<UAbilitySystemComponent>(TEXT("AbilitySystemComponent"));
	AbilitySystemComponent->SetIsReplicated(true);
}

UAbilitySystemComponent* ATopDownRPGPlayerState::GetAbilitySystemComponent() const
{
	return AbilitySystemComponent;
}

void ATopDownRPGPlayerState::InitAbilityAvatar(APawn* Avatar)
{
	AbilitySystemComponent->InitAbilityActorInfo(this, Avatar);
}

void ATopDownRPGPlayerState::ClearAbilityAvatar(const APawn* Avatar)
{
	if (AbilitySystemComponent->GetAvatarActor() == Avatar)
	{
		AbilitySystemComponent->SetAvatarActor(nullptr);
	}
}
