// Fill out your copyright notice in the Description page of Project Settings.


#include "StateMachine/Character/CustomScripts/DashCombatState.h"

#include "Characters/CharacterInputManager.h"
#include "StateMachine/Character/CharacterStateMachineManager.h"
#include "Characters/FightingCharacter.h"

void UDashCombatState::EnterState(UStateMachineManager* StateMachineManager)
{
	if (CombatStateMachine && StateInformation->AnimMontage && FightingCharacter)
	{
		FightingCharacter->PlayActionAnimation(
			StateInformation->AnimMontage,
			CombatInformation->bIsPerformingAction,
			CombatInformation->bCanMove,
			CombatInformation->bCanJump,
			CombatInformation->bCanRotate);


		FightingCharacter->InitiateDash(FightingCharacter->GetInputManager()->GetCameraInputDir(), StateInformation->AnimMontage->GetPlayLength() * 0.5f);
	}
}

void UDashCombatState::UpdateState(UStateMachineManager* StateMachineManager)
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

void UDashCombatState::ExitState(UStateMachineManager* StateMachineManager)
{
	
}
