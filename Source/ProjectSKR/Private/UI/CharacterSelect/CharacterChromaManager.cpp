// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/CharacterSelect/CharacterChromaManager.h"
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
	//ChromaSelects[0]->GetCharacterClass();
	/*if (!ChromaSelects[0]->IsVisible() && !ChromaSelects[1]->IsVisible()) {
		GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Cyan, FString::Printf(TEXT("one or both are hidden")));
		return false;
	}*/
	//if (ChromaSelects.Num() <= 1) { return false; }
	//&& ChromaSelects[0]->GetIsVisible() && !ChromaSelects[1]->GetIsVisible()
	return ChromaSelects.Num() > 1  && ChromaSelects[0]->HasValidChromaData() && ChromaSelects[1]->HasValidChromaData() && ChromaSelects[0]->GetCharacterClass() == ChromaSelects[1]->GetCharacterClass();
}


void ACharacterChromaManager::AddChromaSelect(UCharacterChromaSelect* selector)
{

	//selector->AddToViewport();
	selector->SetVisibility(ESlateVisibility::Collapsed);
	ChromaSelects.Add(selector);

}

void ACharacterChromaManager::MoveSelect(int PlayerIndex, int MoveBy)
{
	int WrappedValue = FMath::WrapExclusive(ChromaSelects[PlayerIndex]->GetSelectedColor() + MoveBy, 0, ChromaSelects[PlayerIndex]->GetChromaDataSize());
	
	//GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Cyan, FString::Printf(TEXT("Moving")));

	if (AreClassesEqual() && (WrappedValue == ChromaSelects[0]->GetSelectedColor() || WrappedValue == ChromaSelects[1]->GetSelectedColor())) {
		WrappedValue = FMath::WrapExclusive(WrappedValue + (MoveBy == 0 ? 1 : MoveBy), 0, ChromaSelects[PlayerIndex]->GetChromaDataSize());
	}

	ChromaSelects[PlayerIndex]->ChangePosition(WrappedValue, MoveBy);
}


void ACharacterChromaManager::SelectColor(int PlayerIndex)
{
	Instance->Server_SetPlayerChromaByIndex_Implementation(PlayerIndex, ChromaSelects[PlayerIndex]->GetChroma());
}

void ACharacterChromaManager::LoadChromaInfo(int PlayerIndex, TArray<FCharacterChromaData> ChromaData, TSubclassOf<AFightingCharacter> CharacterClass)
{
	if (ChromaData.IsEmpty()) { return; }
	//GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Purple, FString::Printf(TEXT("chromas size %i"), ChromaData.Num()));

	//if (ChromaSelects[PlayerIndex]->HasValidChromaData()) {
	ChromaSelects[PlayerIndex]->LoadChromaData(ChromaData, CharacterClass);

	//ChromaSelects.Num() > 1 && ChromaSelects[0]->GetCharacterClass() == ChromaSelects[1]->GetCharacterClass()

	if (AreClassesEqual() && ChromaSelects[0]->GetCharacterClass() == ChromaSelects[1]->GetCharacterClass() && (ChromaSelects[PlayerIndex]->GetSelectedColor() == ChromaSelects[PlayerIndex == 0 ? 0 : 1]->GetSelectedColor())) {
		ChromaSelects[PlayerIndex]->LoadChromaData(ChromaData, CharacterClass, 1);
		GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Purple, FString::Printf(TEXT("Equal Classes")));

	}
		//ChromaSelects[PlayerIndex]->AddToViewport();
	//}
}

void ACharacterChromaManager::HideSelector(int PlayerIndex)
{
	ChromaSelects[PlayerIndex]->SetVisibility(ESlateVisibility::Collapsed);
}

void ACharacterChromaManager::UpdateDisplay(int PlayerIndex)
{
	ChromaSelects[PlayerIndex]->UpdateDisplay();
}

bool ACharacterChromaManager::GetIsSelectValid(int PlayerIndex)
{
	return ChromaSelects[PlayerIndex]->HasValidChromaData();
}


