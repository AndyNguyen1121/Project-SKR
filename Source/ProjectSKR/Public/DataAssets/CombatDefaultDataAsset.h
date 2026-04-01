// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CombatStateDataAsset.h"
#include "FightingCharacterDataAsset.h"
#include "CombatDefaultDataAsset.generated.h"

/**
 * 
 */

USTRUCT()
struct FReactionStates
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, Category="REQUIRED REACTION STATES")
	UCombatStateDataAsset* StunL;

	UPROPERTY(EditAnywhere, Category="REQUIRED REACTION STATES")
	UCombatStateDataAsset* StunH;

	UPROPERTY(EditAnywhere, Category="REQUIRED REACTION STATES")
	UCombatStateDataAsset* BlockFlinchCrouch;

	UPROPERTY(EditAnywhere, Category="REQUIRED REACTION STATES")
	UCombatStateDataAsset* BlockFlinchStanding;
};

UCLASS()
class PROJECTSKR_API UCombatDefaultDataAsset : public UFightingCharacterDataAsset
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere)
	TArray<UCombatStateDataAsset*> AdditionalStates;

	UPROPERTY(EditAnywhere)
	FReactionStates ReactionStates;
	
};
