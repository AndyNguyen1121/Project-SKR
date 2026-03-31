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
	virtual void EnterState() override;
	virtual void UpdateState() override;
	virtual void ExitState() override;
	
};
