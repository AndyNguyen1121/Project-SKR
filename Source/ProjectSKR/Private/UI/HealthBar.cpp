// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/HealthBar.h"
#include "Components/ProgressBar.h"
#include "Characters/FightingCharacter.h"


void UHealthBar::NativeConstruct()
{
	RedBar->SetBarFillType(BarOrientation);
	HealthBar->SetBarFillType(BarOrientation);

	RedBarPercent = 1;

	HealthBar->PercentDelegate.BindUFunction(this, "UpdateHealthBar");
	HealthBar->SynchronizeProperties();

	RedBar->PercentDelegate.BindUFunction(this, "UpdateRedBar");
	RedBar->SynchronizeProperties();

	Super::NativeConstruct();
}

void UHealthBar::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);

	if (AnimateRedBar && IsValid(Player)) {
		if (ElapsedTime < RedBarDecayTime) {
			ElapsedTime += InDeltaTime;
			//RedBar->SetPercent(FMath::Lerp(RedBarStartValue, Player->GetHealth() / Player->GetMaxHealth(), ElapsedTime / RedBarDecayTime));
			//RedBar->SynchronizeProperties();
			RedBarPercent = FMath::Lerp(RedBarStartValue, Player->GetHealth() / Player->GetMaxHealth(), ElapsedTime / RedBarDecayTime);
			//RedBar->SetPercent(RedBarPercent);
		}
		else {
			RedBarStartValue = -1;
			AnimateRedBar = false;
			ElapsedTime = 0;
		}
	}
}



void UHealthBar::StartTakingDamage_Implementation()
{
	//if (Player != player) { return; }
	if (RedBarStartValue == -1) {
		RedBarStartValue = RedBarPercent = Player->GetHealth() / Player->GetMaxHealth();
		//RedBar->SetPercent(RedBarPercent);
		//RedBar->SynchronizeProperties();
	}
	else if (AnimateRedBar) {
		AnimateRedBar = false;
		RedBarStartValue = RedBarPercent;
		//RedBar->SetPercent(RedBarPercent);
		//RedBarPercent = RedBar->GetPercent();
		//RedBar->SetPercent(RedBarPercent);
		//RedBar->SynchronizeProperties();
	}

}

void UHealthBar::StoppedTakingDamage_Implementation()
{
	if (AnimateRedBar || RedBarPercent == -1) { return; }

	AnimateRedBar = true;
	ElapsedTime = 0;
}

void UHealthBar::LoadPlayerData(AFightingCharacter* player)
{
	Player = player;

	Player->PlayerHealthBar = this;
}

float UHealthBar::UpdateHealthBar()
{
	if (!IsValid(Player)) {
		return 1;
	}
	return Player->GetHealth() / Player->GetMaxHealth();
}

float UHealthBar::UpdateRedBar()
{
	return RedBarPercent;
}
