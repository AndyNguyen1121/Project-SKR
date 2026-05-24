// Fill out your copyright notice in the Description page of Project Settings.


#include "StateMachine/Character/CharacterCombatStateTemplate.h"

#include "Characters/CharacterBoxManager.h"
#include "Characters/CharacterCombatManager.h"
#include "DataAssets/FightingCharacterDataAsset.h"
#include "Characters/FightingCharacter.h"
#include "ProjectSKR/DebugMacros.h"
#include "StateMachine/Character/CharacterStateMachineManager.h"

void UCharacterCombatStateTemplate::EnterState()
{
	FightingCharacter->GetCombatManager()->Server_SetAttackMoveCancelled(false);
	FightingCharacter->GetCombatManager()->bStopAttackMoveOnHit = false;
	FightingCharacter->GetCombatManager()->Server_SetCurrentAttackMoveVelocity(FVector::ZeroVector);
	FightingCharacter->Server_RotateTowardsEnemy();
	if (CombatStateMachine && StateInformation->AnimMontage && FightingCharacter)
	{
		FightingCharacter->PlayActionAnimation(
			StateInformation->AnimMontage,
			CombatInformation->bIsPerformingAction,
			CombatInformation->bCanMove,
			CombatInformation->bCanJump,
			CombatInformation->bCanRotate);
	}
}

void UCharacterCombatStateTemplate::UpdateState()
{
	if (!FightingCharacter || !FightingCharacter->IsLocallyControlled())
		return;
	
	if (CombatStateMachine)
	{
		TArray<UCombatStateDataAsset*> TransitionStates = CombatStateMachine->GetCurrentTransitionStates();
		for (UCombatStateDataAsset* TransitionState : TransitionStates)
		{
			if (UFightingCharacterDataAsset* CombatState = Cast<UFightingCharacterDataAsset>(TransitionState))
			{
				if (CombatStateMachine->CheckTransitionCriteria(CombatState))
				{
					CombatStateMachine->SwitchState(CombatState);
				}
			}
		}
	}
	
}

void UCharacterCombatStateTemplate::ExitState()
{
	if (CombatStateMachine)
		CombatStateMachine->GetFightingCharacter()->GetBoxManager()->SetAllHitBoxDamageActive(false);
}
