// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CharacterCombatBaseState.h"
#include "StateMachine/BaseScripts/CombatBaseState.h"
#include "CharacterCombatStateTemplate.generated.h"

class UCharacterCombatDataAsset;
/**
 * 
 */
UCLASS()
class PROJECTSKR_API UCharacterCombatStateTemplate : public UCharacterCombatBaseState
{
	GENERATED_BODY()
public:
	virtual void EnterState(UStateMachineManager* StateMachineManager) override;
	virtual void UpdateState(UStateMachineManager* StateMachineManager) override;
	virtual void ExitState(UStateMachineManager* StateMachineManager) override;
	
};
