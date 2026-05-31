// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataTable.h"
#include "UI/CharacterSelect/CharacterChromaSelect.h"
#include "ChromaDataTable.generated.h"

//struct FChromaData;
//struct FCharacterChromaData;

USTRUCT(Blueprintable)
struct PROJECTSKR_API FChromaDataRow : public FTableRowBase
{
	GENERATED_USTRUCT_BODY()

public:
	FChromaDataRow();
	~FChromaDataRow();

	void OnDataTableChanged(const UDataTable* InDataTable, const FName InRowName) override;

public:


	//UPROPERTY(EditAnywhere, BlueprintReadOnly)
	//TArray<struct FCharacterChromaData> ChromaData;
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FCharacterChromaData ChromaData;
};
