// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "UI/CharacterSelect/CharacterChromaSelect.h"
#include "CharacterChromaManager.generated.h"
 

UCLASS()
class PROJECTSKR_API ACharacterChromaManager : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ACharacterChromaManager();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	bool AreClassesEqual();

public:

	void AddChromaSelect(class UCharacterChromaSelect* selector);

	void MoveSelect(int PlayerIndex, int MoveBy);
	//void MoveSelect(int PlayerIndex, FVector2D MoveBy);

	void SelectColor(int PlayerIndex);

	void LoadChromaInfo(int PlayerIndex, TArray<FCharacterChromaData> ChromaData, TSubclassOf<class AFightingCharacter> CharacterClass);
	void LoadChromaInfo(int PlayerIndex, TSubclassOf<class AFightingCharacter> CharacterClass);

	void UpdateDisplay(int PlayerIndex);

	bool GetIsSelectValid(int PlayerIndex);

	void ResetChromaData(int PlayerIndex);

	UCharacterChromaSelect* GetSelector(int PlayerIndex);
protected:
	TArray<class UCharacterChromaSelect*> ChromaSelects;

	class UFightingGameInstance* Instance;
};
