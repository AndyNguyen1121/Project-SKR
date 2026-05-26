// Fill out your copyright notice in the Description page of Project Settings.
#include "StateMachine/Character/CustomScripts/JumpCombatState.h"

#include "Characters/CharacterCombatManager.h"
#include "Characters/CharacterInputManager.h"
#include "StateMachine/Character/CharacterStateMachineManager.h"
#include "Characters/FightingCharacter.h"

void UJumpCombatState::EnterState()
{

	if (CombatStateMachine && StateInformation->AnimMontage && FightingCharacter)
	{
		FightingCharacter->Server_SetMovementMode(MOVE_Falling);
		FightingCharacter->InitiateJump(FightingCharacter->GetInputManager()->GetCameraInputDir());
		CombatStateMachine->SetCurrentTransitionStatesSetToIdle();
		FightingCharacter->GetCombatManager()->Server_SetAttackMoveIsActive(false);
		
		FightingCharacter->PlayActionAnimation(
			StateInformation->AnimMontage,
			CombatInformation->bIsPerformingAction,
			CombatInformation->bCanMove,
			CombatInformation->bCanJump,
			CombatInformation->bCanRotate);
	}
}

void UJumpCombatState::UpdateState()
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

void UJumpCombatState::ExitState()
{
	
}
