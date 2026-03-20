// Fill out your copyright notice in the Description page of Project Settings.


#include "StateMachine/Character/CharacterCombatStateTemplate.h"

#include "Characters/CharacterBoxManager.h"
#include "DataAssets/FightingCharacterDataAsset.h"
#include "Characters/FightingCharacter.h"
#include "ProjectSKR/DebugMacros.h"
#include "StateMachine/Character/CharacterStateMachineManager.h"

void UCharacterCombatStateTemplate::EnterState(UStateMachineManager* StateMachineManager)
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

void UCharacterCombatStateTemplate::UpdateState(UStateMachineManager* StateMachineManager)
{
	if (!FightingCharacter->IsLocallyControlled())
		return;
	
	if (CombatStateMachine)
	{
		for (UCombatStateDataAsset* TransitionState : CombatStateMachine->CurrentTransitionStatesSet)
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

void UCharacterCombatStateTemplate::ExitState(UStateMachineManager* StateMachineManager)
{
	if (CombatStateMachine)
		CombatStateMachine->GetFightingCharacter()->GetBoxManager()->SetAllHitBoxDamageActive(false);
}
