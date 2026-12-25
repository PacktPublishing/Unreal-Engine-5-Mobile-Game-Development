// Copyright Epic Games, Inc. All Rights Reserved.

#include "TopDownRPGCharacter.h"
#include "TopDownRPGPlayerState.h"
#include "UObject/ConstructorHelpers.h"
#include "Camera/CameraComponent.h"
#include "Components/DecalComponent.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/SpringArmComponent.h"
#include "Materials/Material.h"
#include "Engine/World.h"

ATopDownRPGCharacter::ATopDownRPGCharacter()
{
	// Set size for player capsule
	GetCapsuleComponent()->InitCapsuleSize(42.f, 96.0f);

	// Don't rotate character to camera direction
	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;

	// Configure character movement
	GetCharacterMovement()->bOrientRotationToMovement = true;
	GetCharacterMovement()->RotationRate = FRotator(0.f, 640.f, 0.f);
	GetCharacterMovement()->bConstrainToPlane = true;
	GetCharacterMovement()->bSnapToPlaneAtStart = true;

	// Create the camera boom component
	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));

	CameraBoom->SetupAttachment(RootComponent);
	CameraBoom->SetUsingAbsoluteRotation(true);
	CameraBoom->TargetArmLength = 800.f;
	CameraBoom->SetRelativeRotation(FRotator(-60.f, 0.f, 0.f));
	CameraBoom->bDoCollisionTest = false;

	// Create the camera component
	TopDownCameraComponent = CreateDefaultSubobject<UCameraComponent>(TEXT("TopDownCamera"));

	TopDownCameraComponent->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
	TopDownCameraComponent->bUsePawnControlRotation = false;

	// Activate ticking in order to update the cursor every frame.
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.bStartWithTickEnabled = true;
}

UAbilitySystemComponent* ATopDownRPGCharacter::GetAbilitySystemComponent() const
{
	const ATopDownRPGPlayerState* State = GetPlayerState<ATopDownRPGPlayerState>();
	return State ? State->GetAbilitySystemComponent() : nullptr;
}

void ATopDownRPGCharacter::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);
	if (ATopDownRPGPlayerState* State = GetPlayerState<ATopDownRPGPlayerState>())
	{
		State->InitAbilityAvatar(this);
	}
}

void ATopDownRPGCharacter::UnPossessed()
{
	if (ATopDownRPGPlayerState* State = GetPlayerState<ATopDownRPGPlayerState>())
	{
		State->ClearAbilityAvatar(this);
	}
	Super::UnPossessed();
}

void ATopDownRPGCharacter::OnRep_PlayerState()
{
	Super::OnRep_PlayerState();
	if (ATopDownRPGPlayerState* State = GetPlayerState<ATopDownRPGPlayerState>())
	{
		State->InitAbilityAvatar(this);
	}
}

FTopDownRPGAnimationData ATopDownRPGCharacter::GetAnimationData_Implementation() const
{
	FTopDownRPGAnimationData Data;
	Data.Velocity = GetVelocity();
	Data.GroundSpeed = Data.Velocity.Size2D();
	if (const UCharacterMovementComponent* Movement = GetCharacterMovement())
	{
		Data.bIsInAir = Movement->IsFalling();
		Data.Acceleration = Movement->GetCurrentAcceleration();
		Data.bOrientRotationToMovement = Movement->bOrientRotationToMovement;
	}
	return Data;
}

void ATopDownRPGCharacter::BeginPlay()
{
	Super::BeginPlay();

	// stub
}

void ATopDownRPGCharacter::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);

	// stub
}
