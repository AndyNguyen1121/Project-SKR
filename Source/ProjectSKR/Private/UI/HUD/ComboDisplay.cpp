// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/HUD/ComboDisplay.h"
#include "Characters/FightingCharacter.h"
#include "Components/TextBlock.h"
#include "Components/ProgressBar.h"
#include "Characters/CharacterCombatManager.h"

void UComboDisplay::NativeConstruct()
{
	Super::NativeConstruct();

	ComboCountDisplay->SetText(FText::FromString(FString::FromInt(10)));
	ComboSpinOutMeter->SetPercent(0.5);
}

void UComboDisplay::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);

	if (IsDecaying) {
		CurrentTime += InDeltaTime;
		if (CurrentTime >= DecayTime) {
			ComboCount = 0;
			IsDecaying = false;
			CurrentTime = 0;
			ComboCountDisplay->SetVisibility(ESlateVisibility::Hidden);
			ComboSpinOutMeter->SetVisibility(ESlateVisibility::Hidden);
		}

	}
}

void UComboDisplay::RegisterPlayer(AFightingCharacter* player)
{
	Player = player;
	if (Player != nullptr) {
		//GEngine->AddOnScreenDebugMessage(-1, 10.0f, FColor::Green, FString::Printf(TEXT("Valid Player")));
		ComboCountDisplay->SetVisibility(ESlateVisibility::Hidden);
		ComboSpinOutMeter->SetVisibility(ESlateVisibility::Hidden);
		player->GetCombatManager()->OnUpdateComboMeter.BindUObject(this, &UComboDisplay::UpdateComboMeter);
		player->GetCombatManager()->OnUpdateComboCount.BindUObject(this, &UComboDisplay::UpdateComboCount);

		IsDecaying = false;
	}

}

void UComboDisplay::UpdateComboCount()
{
	ComboCountDisplay->SetVisibility(ComboCount >= 0 ? ESlateVisibility::Visible : ESlateVisibility::Hidden);
	ComboSpinOutMeter->SetVisibility(ComboCount >= 0 ? ESlateVisibility::Visible : ESlateVisibility::Hidden);
	ComboCount++;
	//GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Red, FString::Printf(TEXT("combo count %i"), ComboCount));
	
	if (ComboCount < 1) {
		//GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Green, FString::Printf(TEXT("combo less than 1")));
		return; 
	}
	if (IsDecaying) {
		IsDecaying = false;
	}
	
	ComboCountDisplay->SetText(FText::FromString(FString::FromInt(ComboCount)));
	
}

void UComboDisplay::UpdateComboMeter(float MeterPercent)
{
	if (MeterPercent < 0 ) { 
		if (!IsDecaying) {
			CurrentTime = 0;
			IsDecaying = true;
		}
		ComboCount = 0;
		ComboCountDisplay->SetVisibility(ESlateVisibility::Hidden);
		ComboSpinOutMeter->SetVisibility(ESlateVisibility::Hidden);
		ComboSpinOutMeter->SetPercent(0);
		return; 
	}
	
	ComboSpinOutMeter->SetPercent(MeterPercent);
}
