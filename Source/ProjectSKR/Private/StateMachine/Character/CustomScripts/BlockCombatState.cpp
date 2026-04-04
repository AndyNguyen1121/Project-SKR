// Fill out your copyright notice in the Description page of Project Settings.


#include "StateMachine/Character/CustomScripts/BlockCombatState.h"

#include "Characters/CharacterCombatManager.h"
#include "Characters/CharacterInputManager.h"
#include "StateMachine/Character/CharacterStateMachineManager.h"
#include "Characters/FightingCharacter.h"
#include "ProjectSKR/DebugMacros.h"

void UBlockCombatState::EnterState()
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

void UBlockCombatState::UpdateState()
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
	
	if (FightingCharacter->IsLocallyControlled() && !FightingCharacter->GetCombatManager()->bIsBlocking)
	{
		CombatStateMachine->SwitchToIdle();
	}
}

void UBlockCombatState::ExitState()
{
	FightingCharacter->CancelAnimMontage();
}
