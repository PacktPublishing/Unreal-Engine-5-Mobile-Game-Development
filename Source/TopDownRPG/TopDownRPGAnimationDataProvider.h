// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "TopDownRPGAnimationDataProvider.generated.h"

USTRUCT(Blueprintable, BlueprintType)
struct TOPDOWNRPG_API FTopDownRPGAnimationData
{
	GENERATED_BODY()

	/** World-space velocity in centimeters per second. */
	UPROPERTY(BlueprintReadOnly, Category = "Animation")
	FVector Velocity = FVector::ZeroVector;

	/** World-space acceleration in centimeters per second squared. */
	UPROPERTY(BlueprintReadOnly, Category = "Animation")
	FVector Acceleration = FVector::ZeroVector;

	/** Horizontal speed in centimeters per second. */
	UPROPERTY(BlueprintReadOnly, Category = "Animation")
	float GroundSpeed = 0.f;

	UPROPERTY(BlueprintReadOnly, Category = "Animation")
	bool bIsInAir = false;

	UPROPERTY(BlueprintReadOnly, Category = "Animation")
	bool bOrientRotationToMovement = false;
};

UINTERFACE(BlueprintType)
class TOPDOWNRPG_API UTopDownRPGAnimationDataProvider : public UInterface
{
	GENERATED_BODY()
};

class TOPDOWNRPG_API ITopDownRPGAnimationDataProvider
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "Animation")
	FTopDownRPGAnimationData GetAnimationData() const;
};
