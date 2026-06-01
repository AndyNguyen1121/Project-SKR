// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/CharacterSelect/CharacterChromaManager.h"
#include "UI/CharacterSelect/CharacterSelectUI.h"
#include "Characters/FightingCharacter.h"
#include "Kismet/GameplayStatics.h"
#include "Game/GameInstance/FightingGameInstance.h"




// Sets default values
ACharacterChromaManager::ACharacterChromaManager()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

// Called when the game starts or when spawned
void ACharacterChromaManager::BeginPlay()
{
	Super::BeginPlay();

	Instance = Cast<UFightingGameInstance>(UGameplayStatics::GetGameInstance(GetWorld()));
}

bool ACharacterChromaManager::AreClassesEqual()
{	
	if (ChromaSelects.Num() <= 1) {
		//GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Cyan, FString::Printf(TEXT("less than 1")));
		return false;
	}
	//return ChromaSelects.Num() > 1 && (ChromaSelects[0]->IsVisible() || ChromaSelects[0]->IsDoneWithSelection) && (ChromaSelects[1]->HasValidChromaData() || ChromaSelects[1]->IsDoneWithSelection) && ChromaSelects[0]->GetCharacterClass() == ChromaSelects[1]->GetCharacterClass();
	return ChromaSelects[0]->GetCharacterClass() == ChromaSelects[1]->GetCharacterClass();
}


void ACharacterChromaManager::AddChromaSelect(UCharacterChromaSelect* selector)
{
	selector->SetVisibility(ESlateVisibility::Collapsed);
	ChromaSelects.Add(selector);

}

void ACharacterChromaManager::MoveSelect(int PlayerIndex, int MoveBy)
{
	int WrappedValue = FMath::WrapExclusive(ChromaSelects[PlayerIndex]->GetSelectedColor() + MoveBy, 0, ChromaSelects[PlayerIndex]->GetChromaDataSize());

	if (AreClassesEqual() && (WrappedValue == ChromaSelects[0]->GetSelectedColor() || WrappedValue == ChromaSelects[1]->GetSelectedColor())) {
		WrappedValue = FMath::WrapExclusive(WrappedValue + (MoveBy == 0 ? 1 : MoveBy), 0, ChromaSelects[PlayerIndex]->GetChromaDataSize());
	}

	ChromaSelects[PlayerIndex]->ChangePosition(WrappedValue, MoveBy);
}


void ACharacterChromaManager::SelectColor(int PlayerIndex)
{
	ChromaSelects[PlayerIndex]->IsDoneWithSelection = true;
	Instance->Server_SetPlayerChromaByIndex_Implementation(PlayerIndex, ChromaSelects[PlayerIndex]->GetChroma());
}

void ACharacterChromaManager::LoadChromaInfo(int PlayerIndex, TArray<FCharacterChromaData> ChromaData, TSubclassOf<AFightingCharacter> CharacterClass)
{
	if (ChromaData.IsEmpty()) { ResetChromaData(PlayerIndex); return; }

	ChromaSelects[PlayerIndex]->LoadChromaData(ChromaData, CharacterClass);


	// && (ChromaSelects[0]->IsDoneWithSelection && ChromaSelects[1]->IsDoneWithSelection
	if (AreClassesEqual() && (ChromaSelects[0]->GetSelectedColor() == ChromaSelects[1]->GetSelectedColor() && (ChromaSelects[0]->IsDoneWithSelection || ChromaSelects[1]->IsDoneWithSelection))) {
		int val = ChromaSelects[PlayerIndex]->GetSelectedColor() == 1 ? 0 : 1;
		//GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Cyan, FString::Printf(TEXT("val %i"), val));
		ChromaSelects[PlayerIndex]->LoadChromaData(ChromaData, CharacterClass, val);
	}

}

void ACharacterChromaManager::LoadChromaInfo(int PlayerIndex,TSubclassOf<AFightingCharacter> CharacterClass)
{
	if (CharacterClass == TSubclassOf<AFightingCharacter>()) { ResetChromaData(PlayerIndex); return; }
	if (CharacterClass.GetDefaultObject()->GetChromaData() == nullptr) {  return; }

	//GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Blue, FString::Printf(TEXT("No Chroma Datat")));

	ChromaSelects[PlayerIndex]->LoadChromaData(CharacterClass);


	// && (ChromaSelects[0]->IsDoneWithSelection && ChromaSelects[1]->IsDoneWithSelection
	if (AreClassesEqual() && (ChromaSelects[0]->GetSelectedColor() == ChromaSelects[1]->GetSelectedColor() && (ChromaSelects[0]->IsDoneWithSelection || ChromaSelects[1]->IsDoneWithSelection))) {
		int val = ChromaSelects[PlayerIndex]->GetSelectedColor() == 1 ? 0 : 1;
		//GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Cyan, FString::Printf(TEXT("val %i"), val));
		ChromaSelects[PlayerIndex]->LoadChromaData(CharacterClass, val);
	}

}


void ACharacterChromaManager::UpdateDisplay(int PlayerIndex)
{
	ChromaSelects[PlayerIndex]->UpdateDisplay();
}

bool ACharacterChromaManager::GetIsSelectValid(int PlayerIndex)
{
	return ChromaSelects[PlayerIndex]->HasValidChromaData();
}

void ACharacterChromaManager::ResetChromaData(int PlayerIndex)
{
	ChromaSelects[PlayerIndex]->IsDoneWithSelection = false;
	ChromaSelects[PlayerIndex]->ResetData();
}

UCharacterChromaSelect* ACharacterChromaManager::GetSelector(int PlayerIndex)
{
	return ChromaSelects[PlayerIndex];
}

