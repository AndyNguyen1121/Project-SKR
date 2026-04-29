// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/BattleUI.h"
#include "UI/ComboDisplay.h"
#include "Characters/FightingCharacter.h"
#include "Components/ProgressBar.h"
#include "ProjectSKR/DebugMacros.h"

void UBattleUI::NativeConstruct()
{
	Player1HealthBar->PercentDelegate.BindUFunction(this, "GetPlayer1HealthBarPercentage");
	Player1HealthBar->SynchronizeProperties();

	Player2HealthBar->PercentDelegate.BindUFunction(this, "GetPlayer2HealthBarPercentage");
	Player2HealthBar->SynchronizeProperties();

	Player1ComboDisplay->RegisterPlayer(Player2);
	Player2ComboDisplay->RegisterPlayer(Player1);
	Super::NativeConstruct();
}

float UBattleUI::GetPlayer1HealthBarPercentage()
{
	if (!IsValid(Player1))
	{
		return 1;
	}
	return Player1->GetHealth() / Player1->GetMaxHealth();
}

float UBattleUI::GetPlayer2HealthBarPercentage()
{
	if (!IsValid(Player2))
	{
		return 1;
	}
	return Player2->GetHealth() / Player2->GetMaxHealth();
}
