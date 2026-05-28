// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "CharacterSelectConfirm.generated.h"

/**
 * 
 */
UCLASS()
class PROJECTSKR_API UCharacterSelectConfirm : public UUserWidget
{
	GENERATED_BODY()
	
protected:
	void NativeConstruct() override;

public:
	UFUNCTION(BlueprintImplementableEvent)
	void FinishedCharacterSelect();

	void DoneWithCharacterSelect();

	UPROPERTY(BlueprintReadWrite)
	TSoftObjectPtr<UWorld> LevelToOpen;

};
