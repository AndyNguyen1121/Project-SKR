// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/HUD/StunDurationBar.h"

#include "Characters/CharacterCombatManager.h"
#include "Characters/FightingCharacter.h"
#include "Components/ProgressBar.h"


void UStunDurationBar::NativeConstruct()
{
	Super::NativeConstruct();
}

void UStunDurationBar::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);
}

void UStunDurationBar::UpdateStunDurationBar(float Duration, float MaxDuration)
{
	StunDurationBar->SetPercent(Duration / MaxDuration);
}

void UStunDurationBar::RegisterPlayer(class AFightingCharacter* player)
{
	FightingCharacter = player;
	if (!IsValid(FightingCharacter))
		return;

	FightingCharacter->GetCombatManager()->OnStunDurationChanged.AddDynamic(this, &UStunDurationBar::UpdateStunDurationBar);
}
