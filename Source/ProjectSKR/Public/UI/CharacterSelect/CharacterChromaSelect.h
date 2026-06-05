// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "UI/CharacterSelect/CharacterSelectUI.h"
#include "CharacterChromaSelect.generated.h"

class UCharacterSelectUI;

USTRUCT(BlueprintType)
struct FChromaData {

	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere)
	int MaterialIndex;

	UPROPERTY(EditAnywhere)
	FColor MainColor;

	UPROPERTY(EditAnywhere)
	FColor EmissionColor;

	FChromaData() {
		MaterialIndex = -1;
		MainColor = FColor(0, 0, 0, 0);
		EmissionColor = FColor(0, 0, 0, 0);
	}

	bool IsValidChroma() {
		return MaterialIndex != -1;
	}
};

USTRUCT(BlueprintType)
struct FCharacterChromaData {
	GENERATED_BODY()

public:
	

	UPROPERTY(EditAnywhere)
	FString ChromaName;

	UPROPERTY(EditAnywhere)
	TArray< FChromaData> ChromaMaterials;

	bool IsValidCharacterChroma() {
		for (FChromaData data : ChromaMaterials) {
			if (data.IsValidChroma()) {
				return true;
			}
		}
		return false;
	}

/*
	FCharacterChromaData() {
		ChromaName = "Base Chroma";
		MainTextureColor = FColor(1,1,0,1);
		MainEmissionColor = FColor(1,1,1,1);
		SubTextureColor = FColor(.5,1,0,1);
		SubEmissionColor = FColor(.6,1,0,1);
	}*/
};

//class AFightingCharacter;
UCLASS(Blueprintable)
class PROJECTSKR_API UCharacterChromaSelect : public UUserWidget
{
	GENERATED_BODY()
	
protected:
	void NativeConstruct() override;

	UFUNCTION()
	void SetIsLockedIn(ECharacterSelectState NewState);
public:
	void UpdateDisplay();

	void LoadChromaData(TArray<FCharacterChromaData> chromaData, TSubclassOf<class AFightingCharacter> characterClass, int StartLocation = 0);

	void LoadChromaData(TSubclassOf<class AFightingCharacter> characterClass, int StartLocation = 0);

	void ChangePosition(int position, int MoveDirection);

	int GetSelectedColor() { return SelectedColor; }
	int GetChromaDataSize() { return ChromaData.Num(); }
	TSubclassOf<class AFightingCharacter> GetCharacterClass();

	bool HasValidChromaData();

	FCharacterChromaData GetChroma();

	void ResetData();

	void SetDelegateRef(FOnSelectStateChange& Callback);

	bool IsDoneWithSelection = false;
protected:
	TArray<FCharacterChromaData> ChromaData;

	int SelectedColor;

	TSubclassOf<class AFightingCharacter> CharacterClass;
	
	UPROPERTY(EditDefaultsOnly)
	USoundBase* RightMoveSound;
	UPROPERTY(EditDefaultsOnly)
	USoundBase* LeftMoveSound;

	UPROPERTY(meta = (BindWidget))
	class UTextBlock* ChromaNameDisplay;
	UPROPERTY(meta = (BindWidget))
	class UImage* ChromaColorDisplay;

	UPROPERTY(meta = (BindWidget))
	class UButton* LeftButton;

	UPROPERTY(meta = (BindWidget))
	class UButton* RightButton;

private:
	class AMenusFightingGameState* MenuState;
};
