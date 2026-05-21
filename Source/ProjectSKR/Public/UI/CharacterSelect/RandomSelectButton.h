// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UI/CharacterSelect/CharacterSelectButton.h"
#include "RandomSelectButton.generated.h"

/**
 * 
 */
UCLASS()
class PROJECTSKR_API URandomSelectButton : public UCharacterSelectButton
{
	GENERATED_BODY()

public:

	//UFUNCTION(BlueprintPure, BlueprintCallable, BlueprintGetter)
	TSubclassOf<class AFightingCharacter> GetCharacter() override; 

protected:

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TArray <TSubclassOf<class AFightingCharacter>> CharacterList;

	
};
