// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/CharacterSelect/ChromaDataTable.h"
#include "Characters/FightingCharacter.h"
#if WITH_EDITOR
#include "DataTableEditorUtils.h"
#endif


FChromaDataRow::FChromaDataRow()
{
	ChromaData = {};
}

FChromaDataRow::~FChromaDataRow()
{
}

void FChromaDataRow::OnDataTableChanged(const UDataTable* InDataTable, const FName InRowName)
{
#if WITH_EDITOR
	FDataTableEditorUtils::RenameRow(const_cast<UDataTable*>(InDataTable), InRowName, FName(ChromaData.ChromaName));
#endif
	
	
}
