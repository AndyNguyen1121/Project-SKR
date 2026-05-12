// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/CharacterSelectDisplay.h"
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
	IsLockedIn = isLockedIn;
	if (isLockedIn) {
		LockedInView->SetText(FText::FromString("Locked In"));
		LockedInView->SetColorAndOpacity(FSlateColor(FLinearColor(0, 1, 0, 1)));
	}
	else {
		LockedInView->SetText(FText::FromString("Not Locked In"));
		LockedInView->SetColorAndOpacity(FSlateColor(FLinearColor(1, 0, 0, 1)));
	}
}
