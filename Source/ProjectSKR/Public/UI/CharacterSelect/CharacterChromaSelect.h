// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "CharacterChromaSelect.generated.h"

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

UCLASS()
class PROJECTSKR_API UCharacterChromaSelect : public UUserWidget
{
	GENERATED_BODY()
	
protected:
	void NativeConstruct() override;

protected:
	TArray< FCharacterChromaData> ChromaData;
};
