// Fill out your copyright notice in the Description page of Project Settings.


#include "StateMachine/Character/CustomScripts/KnockDownCombatState.h"

#include "Characters/CharacterCombatManager.h"
#include "Characters/FightingCharacter.h"
#include "StateMachine/Character/CharacterStateMachineManager.h"

void UKnockDownCombatState::EnterState()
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

	FightingCharacter->Server_SetIsKnockedDown(true);
}

void UKnockDownCombatState::UpdateState()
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

void UKnockDownCombatState::ExitState()
{
	FightingCharacter->Server_SetIsKnockedDown(false);
}

