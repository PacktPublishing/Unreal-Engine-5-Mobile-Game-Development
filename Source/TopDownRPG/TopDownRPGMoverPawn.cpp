// Copyright Epic Games, Inc. All Rights Reserved.

#include "TopDownRPGMoverPawn.h"
#include "TopDownRPGPlayerState.h"
#include "Backends/MoverStandaloneLiaison.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "DefaultMovementSet/CharacterMoverComponent.h"
#include "DefaultMovementSet/NavMoverComponent.h"
#include "Engine/SkeletalMesh.h"
#include "Engine/World.h"
#include "GameFramework/SpringArmComponent.h"
#include "MoverDataModelTypes.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(TopDownRPGMoverPawn)

ATopDownRPGMoverPawn::ATopDownRPGMoverPawn()
{
	Capsule = CreateDefaultSubobject<UCapsuleComponent>(TEXT("Capsule"));
	Capsule->InitCapsuleSize(42.f, 96.f);
	Capsule->SetCollisionProfileName(TEXT("Pawn"));
	Capsule->SetCanEverAffectNavigation(false);
	SetRootComponent(Capsule);

	Mesh = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("Mesh"));
	Mesh->SetupAttachment(Capsule);
	Mesh->SetRelativeLocationAndRotation(FVector(0.f, 0.f, -96.f), FRotator(0.f, -90.f, 0.f));
	Mesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	Mesh->SetCanEverAffectNavigation(false);
	DefaultMesh = TSoftObjectPtr<USkeletalMesh>(
		FSoftObjectPath(TEXT("/Game/Characters/Mannequins/Meshes/SKM_Manny_Simple.SKM_Manny_Simple")));

	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
	CameraBoom->SetupAttachment(Capsule);
	CameraBoom->SetUsingAbsoluteRotation(true);
	CameraBoom->TargetArmLength = 800.f;
	CameraBoom->SetRelativeRotation(FRotator(-60.f, 0.f, 0.f));
	CameraBoom->bDoCollisionTest = false;

	TopDownCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("TopDownCamera"));
	TopDownCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);

	Mover = CreateDefaultSubobject<UCharacterMoverComponent>(TEXT("Mover"));
	Mover->BackendClass = UMoverStandaloneLiaisonComponent::StaticClass();
	NavMover = CreateDefaultSubobject<UNavMoverComponent>(TEXT("NavMover"));
}

void ATopDownRPGMoverPawn::BeginPlay()
{
	Super::BeginPlay();

	PreviousVelocity = Mover->GetVelocity();
	Mover->OnPostFinalize.AddDynamic(this, &ATopDownRPGMoverPawn::UpdateAnimationAcceleration);

	if (!Mesh->GetSkeletalMeshAsset())
	{
		Mesh->SetSkeletalMeshAsset(DefaultMesh.LoadSynchronous());
	}
}

void ATopDownRPGMoverPawn::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Mover->OnPostFinalize.RemoveDynamic(this, &ATopDownRPGMoverPawn::UpdateAnimationAcceleration);
	Super::EndPlay(EndPlayReason);
}

void ATopDownRPGMoverPawn::UpdateAnimationAcceleration(const FMoverSyncState& SyncState, const FMoverAuxStateContext& AuxState)
{
	const FVector Velocity = Mover->GetVelocity();
	const float DeltaSeconds = GetWorld()->GetDeltaSeconds();
	AnimationAcceleration = DeltaSeconds > UE_SMALL_NUMBER
		? (Velocity - PreviousVelocity) / DeltaSeconds
		: FVector::ZeroVector;
	PreviousVelocity = Velocity;
}

FVector ATopDownRPGMoverPawn::GetVelocity() const
{
	return Mover->GetVelocity();
}

UAbilitySystemComponent* ATopDownRPGMoverPawn::GetAbilitySystemComponent() const
{
	const ATopDownRPGPlayerState* State = GetPlayerState<ATopDownRPGPlayerState>();
	return State ? State->GetAbilitySystemComponent() : nullptr;
}

void ATopDownRPGMoverPawn::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);
	if (ATopDownRPGPlayerState* State = GetPlayerState<ATopDownRPGPlayerState>())
	{
		State->InitAbilityAvatar(this);
	}
}

void ATopDownRPGMoverPawn::UnPossessed()
{
	if (ATopDownRPGPlayerState* State = GetPlayerState<ATopDownRPGPlayerState>())
	{
		State->ClearAbilityAvatar(this);
	}
	Super::UnPossessed();
}

void ATopDownRPGMoverPawn::OnRep_PlayerState()
{
	Super::OnRep_PlayerState();
	if (ATopDownRPGPlayerState* State = GetPlayerState<ATopDownRPGPlayerState>())
	{
		State->InitAbilityAvatar(this);
	}
}

FTopDownRPGAnimationData ATopDownRPGMoverPawn::GetAnimationData_Implementation() const
{
	FTopDownRPGAnimationData Data;
	if (Mover)
	{
		Data.Velocity = GetVelocity();
		Data.GroundSpeed = Data.Velocity.Size2D();
		Data.bIsInAir = Mover->IsFalling();
		Data.Acceleration = AnimationAcceleration;
		// The input producer supplies a movement-derived orientation intent.
		Data.bOrientRotationToMovement = true;
	}
	return Data;
}

FVector ATopDownRPGMoverPawn::GetNavAgentLocation() const
{
	return GetActorLocation() - FVector::UpVector * Capsule->GetScaledCapsuleHalfHeight();
}

void ATopDownRPGMoverPawn::ProduceInput_Implementation(int32 SimTimeMs, FMoverInputCmdContext& InputCmdResult)
{
	const FVector DirectInput = ConsumeMovementInputVector();
	FVector NavIntent = FVector::ZeroVector;
	FVector NavVelocity = FVector::ZeroVector;
	NavMover->ConsumeNavMovementData(NavIntent, NavVelocity);

	FCharacterDefaultInputs& Inputs = InputCmdResult.InputCollection.FindOrAddMutableDataByType<FCharacterDefaultInputs>();
	if (!DirectInput.IsNearlyZero())
	{
		Inputs.SetMoveInput(EMoveInputType::DirectionalIntent, DirectInput.GetSafeNormal2D());
	}
	else if (!NavVelocity.IsNearlyZero())
	{
		Inputs.SetMoveInput(EMoveInputType::Velocity, NavVelocity);
	}
	else
	{
		Inputs.SetMoveInput(EMoveInputType::DirectionalIntent, NavIntent);
	}

	Inputs.OrientationIntent = Inputs.GetMoveInput().GetSafeNormal2D();
}
