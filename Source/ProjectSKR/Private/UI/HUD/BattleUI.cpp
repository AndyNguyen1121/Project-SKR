// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/HUD/BattleUI.h"
#include "UI/HUD/ComboDisplay.h"
#include "UI/HUD/HealthBar.h"
#include "Characters/FightingCharacter.h"
#include "Components/ProgressBar.h"
#include "Components/TextBlock.h"
#include "ProjectSKR/DebugMacros.h"
#include "Kismet/GameplayStatics.h"
#include "Game/GameState/FightingGameState.h"
#include "UI/HUD/StunDurationBar.h"

void UBattleUI::NativeConstruct()
{
	//Player1HealthBar->PercentDelegate.BindUFunction(this, "GetPlayer1HealthBarPercentage");
	//Player1HealthBar->SynchronizeProperties();

	//Player2HealthBar->PercentDelegate.BindUFunction(this, "GetPlayer2HealthBarPercentage");
	//Player2HealthBar->SynchronizeProperties();

	if (Player1 && Player2)
	{
		Player1ComboDisplay->RegisterPlayer(Player2);
		Player2ComboDisplay->RegisterPlayer(Player1);
	}

	Options.MaximumIntegralDigits = 2;
	Options.MinimumIntegralDigits = 2;
	Options.MinimumFractionalDigits = 1;
	Options.MaximumFractionalDigits = 1;

	GameState = Cast<AFightingGameState>(UGameplayStatics::GetGameState(GetWorld()));
	
	HourglassDisplay->PercentDelegate.BindUFunction(this, "UpdateHourglass");
	HourglassDisplay->SynchronizeProperties();

	Super::NativeConstruct();
}

void UBattleUI::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);

	RoundTimerDisplay->SetText(FText::AsNumber(GameState->GetRoundTime(), &Options));
	
}


/*void UBattleUI::UpdateTime_Implementation(float time, float MaxTime)
{
	//GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Green, FString::Printf(TEXT("Called")));
	RoundTimerDisplay->SetText(FText::AsNumber(RoundTime, &Options));
}*/

void UBattleUI::AssignPlayer1HealthBar(AFightingCharacter* Character)
{
	Player1HealthBar->LoadPlayerData(Character);
}

void UBattleUI::AssignPlayer2HealthBar(AFightingCharacter* Character)
{
	Player2HealthBar->LoadPlayerData(Character);
}

void UBattleUI::RegisterPlayer1(AFightingCharacter* Character)
{
	this->Player1 = Character;
	Player1ComboDisplay->RegisterPlayer(Player1);
	AssignPlayer1HealthBar(Player1);
	Player1StunDurationBar->RegisterPlayer(Character);
}

void UBattleUI::RegisterPlayer2(AFightingCharacter* Character)
{
	this->Player2 = Character;
	Player2ComboDisplay->RegisterPlayer(Player2);
	AssignPlayer2HealthBar(Player2);
	Player2StunDurationBar->RegisterPlayer(Character);
}

bool UBattleUI::IsCharacterRegister(int index)
{
	if (index == 0) { return IsValid(Player1); }
	else if (index == 1) { return IsValid(Player2); }
	return false;
}

float UBattleUI::UpdateHourglass()
{
	return GameState->GetRoundTimePercent();
}


/*void UBattleUI::StartTakeDamage(AFightingCharacter* Character)
{
	Player1HealthBar->StartTakingDamage(Character);
	Player2HealthBar->StartTakingDamage(Character);
}*/
