// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/HUD/HealthBar.h"
#include "Characters/CharacterCombatManager.h"
#include "Components/ProgressBar.h"
#include "Characters/FightingCharacter.h"
#include "ProjectSKR/DebugMacros.h"
#include "UI/HUD/BattleUI.h"


void UHealthBar::NativeConstruct()
{
	RedBar->SetBarFillType(BarOrientation);
	HealthBar->SetBarFillType(BarOrientation);

	HealthBar->PercentDelegate.BindUFunction(this, "UpdatePlayer1HealthBar");
	HealthBar->SynchronizeProperties();

	RedBar->PercentDelegate.BindUFunction(this, "UpdateRedBar");
	RedBar->SynchronizeProperties();

	Super::NativeConstruct();
}

void UHealthBar::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);
	HandleAnimateRedBar(PlayerRedBarInfo, InDeltaTime);
	
}

void UHealthBar::HandleAnimateRedBar(FRedBarInfo& RedBarInfo, float InDeltaTime)
{
	if (RedBarInfo.AnimateRedBar && IsValid(Player))
	{
		if (RedBarInfo.ElapsedTime < RedBarInfo.RedBarDecayTime)
		{
			RedBarInfo.ElapsedTime += InDeltaTime;
			RedBarInfo.RedBarPercent = FMath::Lerp(RedBarInfo.RedBarStartValue, Player->GetHealth() / Player->GetMaxHealth(), RedBarInfo.ElapsedTime / RedBarInfo. RedBarDecayTime);
		}
		else
		{
			RedBarInfo.RedBarStartValue = -1;
			RedBarInfo.AnimateRedBar = false;
			RedBarInfo.ElapsedTime = 0;
		}
	}
}

void UHealthBar::StartTakingDamage(AFightingCharacter* Character, float RemainingHealth, float DamageTaken)
{
	if (!IsValid(Character))
		return;
	
	if (PlayerRedBarInfo.RedBarStartValue == -1) {
		PlayerRedBarInfo.RedBarStartValue = PlayerRedBarInfo.RedBarPercent = (RemainingHealth + DamageTaken) / Player->GetMaxHealth();
	}
	else if (PlayerRedBarInfo.AnimateRedBar) {
		PlayerRedBarInfo.AnimateRedBar = false;
		PlayerRedBarInfo.RedBarStartValue = PlayerRedBarInfo.RedBarPercent;
	}
}

void UHealthBar::StoppedTakingDamage(AFightingCharacter* Character)
{
	if (!IsValid(Character))
		return;
	
	if (PlayerRedBarInfo.AnimateRedBar || PlayerRedBarInfo.RedBarPercent == -1) { return; }
	PlayerRedBarInfo.AnimateRedBar = true;
	PlayerRedBarInfo.ElapsedTime = 0;
}

void UHealthBar::LoadPlayerData(AFightingCharacter* player)
{
	player->GetCombatManager()->OnDamageStopped.AddDynamic(this, &UHealthBar::StoppedTakingDamage);
	player->OnDamageTaken.AddDynamic(this, &UHealthBar::StartTakingDamage);
	Player = player;
}

float UHealthBar::UpdatePlayer1HealthBar()
{
	if (!IsValid(Player))
		return 1;
	
	return Player->GetHealth() / Player->GetMaxHealth();
}

float UHealthBar::UpdateRedBar()
{
	return PlayerRedBarInfo.RedBarPercent;
}
