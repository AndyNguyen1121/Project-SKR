// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/CharacterSelect/CharacterSelectDisplay.h"
#include "Components/TextBlock.h"
#include "Components/Image.h"
#include "UI/CharacterSelect/CharacterSelectUI.h"
#include "UI/CharacterSelect/CharacterChromaManager.h"


void UCharacterSelectDisplay::NativeConstruct()
{
	Super::NativeConstruct();

	LockedInView->SetText(FText::FromString("Not Locked In"));
	LockedInView->SetColorAndOpacity(FSlateColor(FLinearColor(1, 0, 0, 1)));
	
	CharacterPortrait->SetColorAndOpacity(FLinearColor(0, 0, 0, 0));

	CharacterNameDisplay->SetText(FText::FromString(" "));

	//ChromaSelectDisplay->SetVisibility(ESlateVisibility::Hidden);
}

void UCharacterSelectDisplay::OnSelectStateUpdate(ECharacterSelectState NewState)
{
	IsLockedIn = NewState == ECharacterSelectState::LockedIn || NewState == ECharacterSelectState::Ready;

	switch (NewState)
	{
	case ECharacterSelectState::Character:
		SetLockedInStatus(false);

		break;
	case ECharacterSelectState::Chroma:
		SetLockedInStatus(false);

		break;
	case ECharacterSelectState::LockedIn:
		SetLockedInStatus(true);
		break;
	case ECharacterSelectState::Ready:
		SetLockedInStatus(true);
		break;
	default:
		break;
	}
}

void UCharacterSelectDisplay::LoadData(FString CharacterName, UTexture2D* Portrait)
{
	CharacterPortrait->SetColorAndOpacity(Portrait == nullptr? FLinearColor(0, 0, 0, 0) : FLinearColor(1,1,1,1));
	CharacterPortrait->SetBrushFromTexture(Portrait);
	CharacterNameDisplay->SetText(FText::FromString(CharacterName));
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

/*void UCharacterSelectDisplay::SetDelegate(int PlayerIndex, UCharacterSelectUI* UI)
{
	UI->GetDelegate(PlayerIndex).AddUFunction(this, "OnSelectStateUpdate");
}*/

void UCharacterSelectDisplay::ChangeChromaDisplay(ESlateVisibility NewVisibility)
{
	ChromaSelectDisplay->IsVisable = !(NewVisibility == ESlateVisibility::Hidden || NewVisibility == ESlateVisibility::Collapsed);
	ChromaSelectDisplay->SetVisibility(NewVisibility);
}

void UCharacterSelectDisplay::SetDelegateRef(FOnSelectStateChange& Callback)
{
	//FOnSelectStateChange delegate = Callback;
	Callback.AddUObject(this, &UCharacterSelectDisplay::OnSelectStateUpdate);
}

UCharacterChromaSelect* UCharacterSelectDisplay::GetChromaSelectDisplay()
{
	return ChromaSelectDisplay;
}


/*void UCharacterSelectDisplay::SetDelegate(const FOnSelectStateChange& Callback)
{
	FOnSelectStateChange delegate = Callback;
	delegate.AddUFunction(this, "OnSelectStateUpdate");
}*/
