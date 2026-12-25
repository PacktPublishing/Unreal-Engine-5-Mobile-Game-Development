// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemInterface.h"
#include "GameFramework/Pawn.h"
#include "MoverSimulationTypes.h"
#include "TopDownRPGAnimationDataProvider.h"
#include "TopDownRPGMoverPawn.generated.h"

class UCameraComponent;
class UCapsuleComponent;
class UCharacterMoverComponent;
class UNavMoverComponent;
class USkeletalMesh;
class USkeletalMeshComponent;
class USpringArmComponent;

UCLASS(BlueprintType, Blueprintable)
class TOPDOWNRPG_API ATopDownRPGMoverPawn : public APawn, public IMoverInputProducerInterface,
	public ITopDownRPGAnimationDataProvider,
	public IAbilitySystemInterface
{
	GENERATED_BODY()

public:
	ATopDownRPGMoverPawn();

	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;
	virtual void PossessedBy(AController* NewController) override;
	virtual void UnPossessed() override;
	virtual void OnRep_PlayerState() override;

	virtual FVector GetVelocity() const override;
	virtual FTopDownRPGAnimationData GetAnimationData_Implementation() const override;
	virtual FVector GetNavAgentLocation() const override;
	virtual void ProduceInput_Implementation(int32 SimTimeMs, FMoverInputCmdContext& InputCmdResult) override;

protected:
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

private:
	UFUNCTION()
	void UpdateAnimationAcceleration(const FMoverSyncState& SyncState, const FMoverAuxStateContext& AuxState);

	FVector PreviousVelocity = FVector::ZeroVector;
	FVector AnimationAcceleration = FVector::ZeroVector;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UCapsuleComponent> Capsule;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<USkeletalMeshComponent> Mesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<USpringArmComponent> CameraBoom;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UCameraComponent> TopDownCamera;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UCharacterMoverComponent> Mover;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UNavMoverComponent> NavMover;

	UPROPERTY(EditDefaultsOnly, Category = "Appearance")
	TSoftObjectPtr<USkeletalMesh> DefaultMesh;
};
