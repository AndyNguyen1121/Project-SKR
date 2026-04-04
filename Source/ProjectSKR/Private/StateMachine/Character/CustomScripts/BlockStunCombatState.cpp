// Fill out your copyright notice in the Description page of Project Settings.


#include "StateMachine/Character/CustomScripts/BlockStunCombatState.h"
#include "Characters/FightingCharacter.h"
#include "ProjectSKR/DebugMacros.h"
#include "StateMachine/Character/CharacterStateMachineManager.h"

void UBlockStunCombatState::EnterState()
{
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

void UBlockStunCombatState::UpdateState()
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

void UBlockStunCombatState::ExitState()
{
	
}
