// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/CharacterSelect/CharacterChromaSelect.h"
#include "Characters/FightingCharacter.h"
#include "Components/TextBlock.h"
#include "Components/Button.h"
#include "Components/Image.h"



void UCharacterChromaSelect::NativeConstruct()
{
	Super::NativeConstruct();
}

void UCharacterChromaSelect::LoadChromaData(TArray<FCharacterChromaData> chromaData, TSubclassOf<class AFightingCharacter> characterClass, int StartLocation)
{
	ChromaData = chromaData;
	SelectedColor = StartLocation;
	CharacterClass = characterClass;

	UpdateDisplay();
}
void UCharacterChromaSelect::UpdateDisplay() {
	if (ChromaData.Num() <= 0) { return; }
	//GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Magenta, FString::Printf(TEXT("chromas size %i"), ChromaData[SelectedColor].ChromaMaterials.Num()));
	//ChromaData[SelectedColor].ChromaMaterials.Num() <= 0

	ChromaNameDisplay->SetText(FText::FromString(ChromaData[SelectedColor].ChromaName));
	//if (ChromaData[SelectedColor].ChromaMaterials.Num() > 0)
	ChromaColorDisplay->SetColorAndOpacity(ChromaData[SelectedColor].ChromaMaterials[0].MainColor);
}

void UCharacterChromaSelect::ChangePosition(int Position, int MoveDirection)
{
	//SelectedColor = FMath::WrapExclusive(SelectedColor + MoveBy, 0, ChromaData.Num());
	SelectedColor = Position;
	
	if (MoveDirection > 0) {
		RightButton->OnClicked.Broadcast();
	}
	else if (MoveDirection < 0) {
		LeftButton->OnClicked.Broadcast();
	}
}

TSubclassOf<class AFightingCharacter> UCharacterChromaSelect::GetCharacterClass()
{
	return CharacterClass;
}

bool UCharacterChromaSelect::HasValidChromaData()
{
	return !(ChromaData.IsEmpty() || ChromaData.Num() <= 0);
}

FCharacterChromaData UCharacterChromaSelect::GetChroma() { return ChromaData[SelectedColor]; }


