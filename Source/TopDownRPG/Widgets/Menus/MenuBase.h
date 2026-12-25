// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "MenuBase.generated.h"

class UWidgetAnimation;
/**
 * 
 */
UCLASS()
class TOPDOWNRPG_API UMenuBase : public UUserWidget
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable, Category = "Menu")
	void BlendIn();

	UFUNCTION(BlueprintCallable, Category = "Menu")
	void BlendOut();
	
	FSimpleDelegate& GetOnBlendedOutDelegate();

protected:
	virtual void OnAnimationFinished_Implementation(const UWidgetAnimation* Animation) override;
	
	UPROPERTY(Transient, meta = (BindWidgetAnimOptional))
	TObjectPtr<UWidgetAnimation> BlendInAnim;

	UPROPERTY(Transient, meta = (BindWidgetAnimOptional))
	TObjectPtr<UWidgetAnimation> BlendOutAnim;
	
	FSimpleDelegate OnBlendedOut;
};
