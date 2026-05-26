// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/Button.h"
//#include "Characters/FightingCharacter.h"
#include "CharacterSelectButton.generated.h"

/**
 * 
 */
UCLASS()
class PROJECTSKR_API UCharacterSelectButton : public UButton
{
	GENERATED_BODY()

public:
	//UFUNCTION(BlueprintPure, BlueprintCallable, BlueprintGetter)
	//FVector2D GetGridPos() { return GridPos; }

	UFUNCTION(BlueprintPure, BlueprintCallable, BlueprintGetter)
	virtual TSubclassOf<class AFightingCharacter> GetCharacter() { return ButtonCharacter; }
	UFUNCTION(BlueprintPure, BlueprintCallable, BlueprintGetter)
	virtual TSubclassOf<class AFightingCharacter> GetCharacterColor2();

	//UFUNCTION(BlueprintCallable)
	//void SetGridPos(FVector2D pos) { GridPos = }

	UFUNCTION(BlueprintPure, BlueprintCallable, BlueprintGetter)
	FString GetName() { return CharacterName; }

protected:
	//UPROPERTY(BlueprintReadOnly, EditDefaultsOnly, BlueprintGetter = GetGridPos)
	//FVector2D GridPos;

	UPROPERTY(BlueprintReadOnly, EditAnywhere, BlueprintGetter = GetName)
	FString CharacterName;

	UPROPERTY(BlueprintReadOnly, EditAnywhere, BlueprintGetter = GetCharacter)
	TSubclassOf<class AFightingCharacter> ButtonCharacter;

	UPROPERTY(BlueprintReadOnly, EditAnywhere, BlueprintGetter = GetCharacterColor2)
	TSubclassOf<class AFightingCharacter> ButtonCharacterColor2;
};
