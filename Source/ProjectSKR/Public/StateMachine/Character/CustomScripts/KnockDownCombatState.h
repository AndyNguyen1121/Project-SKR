// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "StateMachine/Character/CharacterCombatBaseState.h"
#include "KnockDownCombatState.generated.h"

/**
 * 
 */
UCLASS()
class PROJECTSKR_API UKnockDownCombatState : public UCharacterCombatBaseState
{
	GENERATED_BODY()

public:
	virtual void EnterState() override;
	virtual void UpdateState() override;
	virtual void ExitState() override;

	UFUNCTION(Server, Reliable)
	void Server_SetIsKnockedDown(bool IsKnocked);
};
