// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "StateMachine/BaseScripts/CombatBaseState.h"
#include "DataAssets/FightingCharacterDataAsset.h"
#include "CharacterCombatBaseState.generated.h"

class UCharacterStateMachineManager;
class AFightingCharacter;
/**
 * 
 */
UCLASS()
class PROJECTSKR_API UCharacterCombatBaseState : public UCombatBaseState
{
	GENERATED_BODY()

protected:
	UPROPERTY()
	AFightingCharacter* FightingCharacter;

	UPROPERTY()
	UCharacterStateMachineManager* CombatStateMachine;

	UPROPERTY()
	UFightingCharacterDataAsset* CombatInformation;

public: 
	virtual void Initialize(UCharacterStateMachineManager* InCombatStateMachine, UCombatStateDataAsset* InStateData, AFightingCharacter* InCharacter)
	{
		CombatStateMachine = InCombatStateMachine;
		StateInformation = InStateData;
		FightingCharacter = InCharacter;

		if (UFightingCharacterDataAsset* CharacterCombatState = Cast<UFightingCharacterDataAsset>(InStateData))
			CombatInformation = CharacterCombatState;
	}
	
};
