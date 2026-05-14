// Fill out your copyright notice in the Description page of Project Settings.


#include "StateMachine/Character/CustomScripts/DashCombatState.h"

#include "Characters/CharacterCombatManager.h"
#include "Characters/CharacterInputManager.h"
#include "StateMachine/Character/CharacterStateMachineManager.h"
#include "Characters/FightingCharacter.h"

void UDashCombatState::EnterState()
{
	if (CombatStateMachine && StateInformation->AnimMontage && FightingCharacter)
	{
		FightingCharacter->PlayActionAnimation(
			StateInformation->AnimMontage,
			CombatInformation->bIsPerformingAction,
			CombatInformation->bCanMove,
			CombatInformation->bCanJump,
			CombatInformation->bCanRotate);

		// Server sync
		FightingCharacter->Server_RotateTowardsEnemy();
		//FightingCharacter->InitiateDash(FightingCharacter->GetInputManager()->GetCameraInputDir(), StateInformation->AnimMontage->GetPlayLength() * 0.5f);
	}
}

void UDashCombatState::UpdateState()
{
	if (!FightingCharacter->IsLocallyControlled())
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

void UDashCombatState::ExitState()
{
	FightingCharacter->GetCombatManager()->Server_SetAttackMoveIsActive(false);
}
