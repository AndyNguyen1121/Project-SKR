// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/BattleUI.h"
#include "UI/ComboDisplay.h"
#include "UI/HealthBar.h"
#include "Characters/FightingCharacter.h"
#include "Components/ProgressBar.h"
#include "Components/TextBlock.h"
#include "ProjectSKR/DebugMacros.h"
#include "Kismet/GameplayStatics.h"
#include "Game/GameState/FightingGameState.h"

void UBattleUI::NativeConstruct()
{
	//Player1HealthBar->PercentDelegate.BindUFunction(this, "GetPlayer1HealthBarPercentage");
	//Player1HealthBar->SynchronizeProperties();

	//Player2HealthBar->PercentDelegate.BindUFunction(this, "GetPlayer2HealthBarPercentage");
	//Player2HealthBar->SynchronizeProperties();

	Player1ComboDisplay->RegisterPlayer(Player2);
	Player2ComboDisplay->RegisterPlayer(Player1);

	Options.MaximumIntegralDigits = 2;
	Options.MinimumIntegralDigits = 2;
	Options.MinimumFractionalDigits = 1;
	Options.MaximumFractionalDigits = 1;

	GameState = Cast<AFightingGameState>(UGameplayStatics::GetGameState(GetWorld()));

	Super::NativeConstruct();
}

void UBattleUI::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);

	RoundTimerDisplay->SetText(FText::AsNumber(GameState->GetRoundTime(), &Options));
	
}

/*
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
}*/

void UBattleUI::UpdateTime_Implementation(float time)
{
	GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Green, FString::Printf(TEXT("Called")));
	RoundTimerDisplay->SetText(FText::AsNumber(RoundTime, &Options));
}

void UBattleUI::AsssignPlayer1HealthBar(AFightingCharacter* Character)
{
	Player1HealthBar->LoadPlayerData(Character);
}

void UBattleUI::AsssignPlayer2HealthBar(AFightingCharacter* Character)
{
	Player2HealthBar->LoadPlayerData(Character);
}

/*void UBattleUI::StartTakeDamage(AFightingCharacter* Character)
{
	Player1HealthBar->StartTakingDamage(Character);
	Player2HealthBar->StartTakingDamage(Character);
}*/
