// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "AbilitySystemInterface.h"
#include "GameFramework/PlayerState.h"
#include "TopDownRPGPlayerState.generated.h"

UCLASS()
class TOPDOWNRPG_API ATopDownRPGPlayerState : public APlayerState, public IAbilitySystemInterface
{
	GENERATED_BODY()

public:
	ATopDownRPGPlayerState();

	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;

	void InitAbilityAvatar(APawn* Avatar);
	void ClearAbilityAvatar(const APawn* Avatar);

private:
	UPROPERTY()
	TObjectPtr<UAbilitySystemComponent> AbilitySystemComponent;
};
