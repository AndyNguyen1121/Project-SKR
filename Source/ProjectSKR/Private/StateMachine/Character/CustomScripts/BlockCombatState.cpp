// Fill out your copyright notice in the Description page of Project Settings.


#include "StateMachine/Character/CustomScripts/BlockCombatState.h"

#include "Characters/CharacterInputManager.h"
#include "StateMachine/Character/CharacterStateMachineManager.h"
#include "Characters/FightingCharacter.h"
#include "ProjectSKR/DebugMacros.h"

void UBlockCombatState::EnterState(UStateMachineManager* StateMachineManager)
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

void UBlockCombatState::UpdateState(UStateMachineManager* StateMachineManager)
{
	if (CombatStateMachine)
	{
		for (UCombatStateDataAsset* TransitionState : StateInformation->TransitionStates)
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
	
	/*if (FightingCharacter->IsLocallyControlled() && !FightingCharacter->bIsBlocking)
	{
		DEBUG_LOG("Unblocking")
		CombatStateMachine->SwitchToIdle();
	}*/
}

void UBlockCombatState::ExitState(UStateMachineManager* StateMachineManager)
{
	FightingCharacter->CancelAnimMontage();
}
