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

void UCharacterChromaSelect::SetIsLockedIn(ECharacterSelectState NewState)
{
	
	IsDoneWithSelection = NewState == ECharacterSelectState::LockedIn || NewState == ECharacterSelectState::Ready || NewState == ECharacterSelectState::Chroma;

	if (IsDoneWithSelection) {
		GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Yellow, FString::Printf(TEXT("true")));
	}
	else {
		GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Yellow, FString::Printf(TEXT("false")));
	}
}

void UCharacterChromaSelect::LoadChromaData(TArray<FCharacterChromaData> chromaData, TSubclassOf<class AFightingCharacter> characterClass, int StartLocation)
{
	if (CharacterClass != TSubclassOf<class AFightingCharacter>() && CharacterClass != characterClass) {
		SelectedColor = StartLocation;
	}

	ChromaData = chromaData;
	CharacterClass = characterClass;

	UpdateDisplay();
}
void UCharacterChromaSelect::UpdateDisplay() {
	if (ChromaData.Num() <= 0) { ResetData(); return; }
	ChromaNameDisplay->SetText(FText::FromString(ChromaData[SelectedColor].ChromaName));
	ChromaColorDisplay->SetColorAndOpacity(ChromaData[SelectedColor].ChromaMaterials[0].MainColor);
}

void UCharacterChromaSelect::ChangePosition(int Position, int MoveDirection)
{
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
	//&& !IsDoneWithSelection
	return !(ChromaData.IsEmpty() || ChromaData.Num() <= 0);
}

FCharacterChromaData UCharacterChromaSelect::GetChroma() { return ChromaData[SelectedColor]; }


void UCharacterChromaSelect::ResetData() {
	IsDoneWithSelection = false;
	ChromaData = {};
	SelectedColor = 0;
	CharacterClass = TSubclassOf<class AFightingCharacter>();
}
void UCharacterChromaSelect::SetDelegateRef(FOnSelectStateChange& Callback)
{
	//FOnSelectStateChange delegate = Callback;
	GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Cyan, FString::Printf(TEXT("setting ref")));
	Callback.AddUObject(this, &UCharacterChromaSelect::SetIsLockedIn);
}