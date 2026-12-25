// Fill out your copyright notice in the Description page of Project Settings.


#include "Widgets/Menus/MenuBase.h"
#include "Animation/WidgetAnimation.h"

void UMenuBase::BlendIn()
{
	if (BlendInAnim)
	{
		PlayAnimation(BlendInAnim);
	}
	else
	{
		SetVisibility(ESlateVisibility::Visible);
	}
}

void UMenuBase::BlendOut()
{
	// No child button would be allowed to interfere with the already ongoing transition
	SetVisibility(ESlateVisibility::HitTestInvisible);
	
	if (BlendOutAnim)
	{
		PlayAnimation(BlendOutAnim); // Removed when it finishes
	}
	else
	{
		RemoveFromParent();
		OnBlendedOut.ExecuteIfBound();
	}
}

FSimpleDelegate& UMenuBase::GetOnBlendedOutDelegate()
{
	return OnBlendedOut;
}

void UMenuBase::OnAnimationFinished_Implementation(const UWidgetAnimation* Animation)
{
	Super::OnAnimationFinished_Implementation(Animation);

	if (Animation == BlendOutAnim)
	{
		RemoveFromParent();
		OnBlendedOut.ExecuteIfBound();
	}
	else if (Animation == BlendInAnim)
	{
		SetVisibility(ESlateVisibility::Visible);
	}
}

