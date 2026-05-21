// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CombatStateDataAsset.h"
#include "FightingCharacterDataAsset.h"
#include "CombatDefaultDataAsset.generated.h"

/**
 * 
 */

class UCharacterCombatDataAsset;

USTRUCT()
struct FReactionStates
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, Category="REQUIRED REACTION STATES")
	UCombatStateDataAsset* StunL;

	UPROPERTY(EditAnywhere, Category="REQUIRED REACTION STATES")
	UCombatStateDataAsset* StunH;

	UPROPERTY(EditAnywhere, Category="REQUIRED REACTION STATES")
	UCombatStateDataAsset* StunOH;

	UPROPERTY(EditAnywhere, Category="REQUIRED REACTION STATES")
	UCombatStateDataAsset* AirStunL;

	UPROPERTY(EditAnywhere, Category="REQUIRED REACTION STATES")
	UCombatStateDataAsset* AirStunH;

	UPROPERTY(EditAnywhere, Category="REQUIRED REACTION STATES")
	UCombatStateDataAsset* KnockDown;

	UPROPERTY(EditAnywhere, Category="REQUIRED REACTION STATES")
	UCombatStateDataAsset* KnockDownReco;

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
	TMap<EReactionState, UCombatStateDataAsset*> ReactionStates;

	UPROPERTY(EditAnywhere)
	TArray<UCombatStateDataAsset*> GrabReactionStates;

	UPROPERTY(EditAnywhere)
	UCombatStateDataAsset* GrabAttack;

	void SyncReactions();
	
	virtual void PostLoad() override;

#if WITH_EDITOR
	virtual void PostEditChangeProperty(FPropertyChangedEvent& PropertyChangedEvent) override;

#endif
	
};
