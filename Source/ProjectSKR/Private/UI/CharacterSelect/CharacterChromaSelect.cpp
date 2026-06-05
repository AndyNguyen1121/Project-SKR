// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/CharacterSelect/CharacterChromaSelect.h"
#include "Characters/FightingCharacter.h"
#include "Components/TextBlock.h"
#include "Components/Button.h"
#include "Components/Image.h"
#include "UI/CharacterSelect/ChromaDataTable.h"
#include "Game/GameState/MenusFightingGameState.h"
#include "Kismet/GameplayStatics.h"



void UCharacterChromaSelect::NativeConstruct()
{
	Super::NativeConstruct();

	MenuState = Cast<AMenusFightingGameState>(UGameplayStatics::GetGameState(GetWorld()));
}

void UCharacterChromaSelect::SetIsLockedIn(ECharacterSelectState NewState)
{
	IsDoneWithSelection = NewState == ECharacterSelectState::LockedIn || NewState == ECharacterSelectState::Ready || NewState == ECharacterSelectState::Chroma;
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
void UCharacterChromaSelect::LoadChromaData(TSubclassOf<class AFightingCharacter> characterClass, int StartLocation)
{
	if(characterClass == TSubclassOf<class AFightingCharacter>()) {
		ChromaData = {};
		CharacterClass = characterClass; 
		return; 
	}
	if (CharacterClass == characterClass) { return; }

	CharacterClass = characterClass;
	SelectedColor = StartLocation;
	ChromaData.Empty();

	FString ContextString;
	UDataTable* table = CharacterClass.GetDefaultObject()->GetChromaData();
	TArray< FName> RowNames = table->GetRowNames();

	for (FName row : RowNames) {
		ChromaData.Add(table->FindRow<FChromaDataRow>(row, ContextString)->ChromaData);
	}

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
	
	//UGameplayStatics::PlaySound2D(GetWorld(), MoveDirection > 0 ? RightMoveSound : LeftMoveSound);
	if (MoveDirection > 0) {
		//GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Orange, FString::Printf(TEXT("Move Right")));
		MenuState->PlaySound(RightMoveSound);

		RightButton->OnClicked.Broadcast();
	}
	else if (MoveDirection < 0) {
		//GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Yellow, FString::Printf(TEXT("Move Left")));
		MenuState->PlaySound(LeftMoveSound);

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
	Callback.AddUObject(this, &UCharacterChromaSelect::SetIsLockedIn);
}