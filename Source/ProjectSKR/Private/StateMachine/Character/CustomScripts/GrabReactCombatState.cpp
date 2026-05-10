// Fill out your copyright notice in the Description page of Project Settings.


#include "StateMachine/Character/CustomScripts/GrabReactCombatState.h"

#include "Characters/FightingCharacter.h"

void UGrabReactCombatState::EnterState()
{
	if (CombatStateMachine && StateInformation->AnimMontage && FightingCharacter)
	{
		FightingCharacter->PlayActionAnimation(StateInformation->AnimMontage, true, false);
	}
}

void UGrabReactCombatState::UpdateState()
{
	
}

void UGrabReactCombatState::ExitState()
{
	
}
