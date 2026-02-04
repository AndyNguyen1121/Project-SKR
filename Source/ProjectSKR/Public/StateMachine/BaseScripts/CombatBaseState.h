// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CombatBaseState.generated.h"

/**
 * 
 */

class UStateMachineManager;
class UCombatStateDataAsset;
UCLASS(Abstract, Blueprintable, BlueprintType)
class PROJECTSKR_API UCombatBaseState : public UObject
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Combat")
	UCombatStateDataAsset* StateInformation;
	
	virtual void EnterState(UStateMachineManager* StateMachineManager) PURE_VIRTUAL(UCombatBaseState::EnterState, );
	virtual void UpdateState(UStateMachineManager* StateMachineManager) PURE_VIRTUAL(UCombatBaseState::UpdateState, );
	virtual void ExitState(UStateMachineManager* StateMachineManager) PURE_VIRTUAL(UCombatBaseState::ExitState, );
};
