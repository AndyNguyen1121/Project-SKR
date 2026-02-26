// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "StateMachine/Character/CharacterCombatBaseState.h"
#include "JumpCombatState.generated.h"

/**
 * 
 */
UCLASS()
class PROJECTSKR_API UJumpCombatState : public UCharacterCombatBaseState
{
	GENERATED_BODY()
public:
	virtual void EnterState(UStateMachineManager* StateMachineManager) override;
	virtual void UpdateState(UStateMachineManager* StateMachineManager) override;
	virtual void ExitState(UStateMachineManager* StateMachineManager) override;
	
};
