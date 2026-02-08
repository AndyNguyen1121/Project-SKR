// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CombatStateDataAsset.h"
#include "FightingCharacterDataAsset.h"
#include "CombatDefaultDataAsset.generated.h"

/**
 * 
 */
UCLASS()
class PROJECTSKR_API UCombatDefaultDataAsset : public UFightingCharacterDataAsset
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere)
	TArray<UCombatStateDataAsset*> AdditionalStates;
};
