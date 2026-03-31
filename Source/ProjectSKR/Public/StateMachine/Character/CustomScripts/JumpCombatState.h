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
	virtual void EnterState() override;
	virtual void UpdateState() override;
	virtual void ExitState() override;
	
};
