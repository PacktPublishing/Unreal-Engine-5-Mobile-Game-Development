// Copyright Epic Games, Inc. All Rights Reserved.

#include "TopDownRPGGameMode.h"
#include "TopDownRPGPlayerState.h"

ATopDownRPGGameMode::ATopDownRPGGameMode()
{
	PlayerStateClass = ATopDownRPGPlayerState::StaticClass();
}