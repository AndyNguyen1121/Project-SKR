// Fill out your copyright notice in the Description page of Project Settings.
#include "StateMachine/Character/CustomScripts/JumpCombatState.h"

#include "Characters/CharacterInputManager.h"
#include "StateMachine/Character/CharacterStateMachineManager.h"
#include "Characters/FightingCharacter.h"

void UJumpCombatState::EnterState(UStateMachineManager* StateMachineManager)
{

	if (CombatStateMachine && StateInformation->AnimMontage && FightingCharacter)
	{
		FightingCharacter->PlayActionAnimation(
			StateInformation->AnimMontage,
			CombatInformation->bIsPerformingAction,
			CombatInformation->bCanMove,
			CombatInformation->bCanJump,
			CombatInformation->bCanRotate);

		if (FightingCharacter->IsLocallyControlled())
		{
			FightingCharacter->Server_HandleJumpInput(FightingCharacter->GetInputManager()->LocalMovementDirection.X);
		}
	}
}

void UJumpCombatState::UpdateState(UStateMachineManager* StateMachineManager)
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
}

void UJumpCombatState::ExitState(UStateMachineManager* StateMachineManager)
{
	
}
