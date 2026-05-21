// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/CharacterSelect/CharacterSelectDisplay.h"
#include "Components/TextBlock.h"

void UCharacterSelectDisplay::NativeConstruct()
{
	Super::NativeConstruct();

	LockedInView->SetText(FText::FromString("Not Locked In"));
	LockedInView->SetColorAndOpacity(FSlateColor(FLinearColor(1, 0, 0, 1)));
	
	CharacterNameDisplay->SetText(FText::FromString(" "));
}

void UCharacterSelectDisplay::LoadData(FString CharacterName)
{
	this->CharacterNameDisplay->SetText(FText::FromString(CharacterName));
}

void UCharacterSelectDisplay::SetLockedInStatus(bool isLockedIn)
{
	if (isLockedIn) {
		//GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Emerald, FString::Printf(TEXT("Set to True")));
		LockedInView->SetText(FText::FromString("Locked In"));
		LockedInView->SetColorAndOpacity(FSlateColor(FLinearColor(0, 1, 0, 1)));
	}
	else {
		//GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Orange, FString::Printf(TEXT("Set to False")));
		LockedInView->SetText(FText::FromString("Not Locked In"));
		LockedInView->SetColorAndOpacity(FSlateColor(FLinearColor(1, 0, 0, 1)));
	}
}

bool UCharacterSelectDisplay::GetIsLockedIn()
{
	 return IsLockedIn; 
}
