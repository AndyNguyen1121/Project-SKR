// Fill out your copyright notice in the Description page of Project Settings.


#include "StateMachine/Character/CharacterStateMachineManager.h"
#include "DataAssets/CombatDefaultDataAsset.h"
#include "Characters/CharacterInputManager.h"
#include "Characters/FightingCharacter.h"
#include "DataAssets/CombatStateDataAsset.h"
#include "ProjectSKR/DebugMacros.h"
#include "GameFramework/PawnMovementComponent.h"
#include "Characters/CharacterBoxManager.h"
#include "Characters/CharacterCombatManager.h"
#include "StateMachine/Character/CharacterCombatBaseState.h"


UCharacterStateMachineManager::UCharacterStateMachineManager()
{
	
}

void UCharacterStateMachineManager::BeginPlay()
{
	FightingCharacter = Cast<AFightingCharacter>(GetOwner());

	if (!FightingCharacter)
	{
		DEBUG_ERR(TEXT("Cannot find CharacterStateMachineManager"));
	}

	// Make sure default state is inside the CombatStatesList
	RetrieveStates(DefaultDataAsset, CombatStateList);
	InitializeStates();
	
	if (DefaultDataAsset)
	{
		CurrentState = CombatStateMap[DefaultDataAsset];
		CurrentState->EnterState();
	}
	else
	{
		DEBUG_ERR(TEXT("Default state is not set."));
	}

	AddTickPrerequisiteActor(FightingCharacter);
}

bool UCharacterStateMachineManager::CheckTransitionCriteria(const UFightingCharacterDataAsset* DataAsset)
{
	
	UCharacterInputManager* InputManager = FightingCharacter->GetInputManager();
	
	if (FightingCharacter && DataAsset)
	{
		// Check if currently doing something or attack window open
		if (FightingCharacter->GetCombatManager()->bIsPerformingAction &&
			!(FightingCharacter->GetCombatManager()->bHitOpponent && FightingCharacter->GetCombatManager()->bAttackCancelWindowActive))
		{
			return false;
		}

		// Grounded Criteria
		const bool bIsGrounded = FightingCharacter->IsGrounded();
		if (DataAsset->bRequireGrounded != bIsGrounded)
		{
			return false;
		}

		// Check inputs
		if (!InputManager->CheckInputCriteria(DataAsset))
		{
			return false;
		}

		// Blocking criteria
		if (DataAsset->bRequireBlocking && !FightingCharacter->GetCombatManager()->bIsBlocking)
		{
			return false;
		}
	}
	else
	{
		
		return false;
	}
	
	return true;
}

void UCharacterStateMachineManager::SwitchStateWithString(const FName& StateName)
{
	for (const TPair<UCombatStateDataAsset*, UCombatBaseState*>& State : CombatStateMap)
	{
		if (State.Key->GetName() == StateName)
		{
			SwitchState(State.Key);
			return;
		}
	}

	DEBUG_ERR("Invalid Argument " + StateName.ToString() + " in SwitchStateWithString")
}

void UCharacterStateMachineManager::SwitchToIdle()
{
	if (DefaultDataAsset)
	{
		SwitchStateWithString(DefaultDataAsset->GetFName());
	}
	else
	{
		DEBUG_ERR("No default data asset")
	}
}

void UCharacterStateMachineManager::SetCurrentTransitionStatesSetToIdle()
{
	CurrentTransitionStatesSet = DefaultDataAsset->TransitionStates;
}

void UCharacterStateMachineManager::Multicast_SwitchState_Implementation(UCombatStateDataAsset* NextState)
{
	SwitchState(NextState);
}

void UCharacterStateMachineManager::Multicast_SwitchStateWithString_Implementation(const FName& StateName)
{
	SwitchStateWithString(StateName);
}

void UCharacterStateMachineManager::InitializeStates()
{
	for (UCombatStateDataAsset* DataAsset : CombatStateList)
	{
		UCombatBaseState* State = NewObject<UCombatBaseState>(this, DataAsset->StateClass.Get());

		if (UCharacterCombatBaseState* CombatState = Cast<UCharacterCombatBaseState>(State))
		{
			CombatState->Initialize(this, DataAsset, FightingCharacter);
			CombatStateMap.Add(DataAsset, State);
		}
		else
		{
			FString ClassName = DataAsset->GetName();
			DEBUG_ERR(ClassName + " is not a combat state.")
		}
	}
}

const TArray<UCombatStateDataAsset*>& UCharacterStateMachineManager::GetCurrentTransitionStates()
{
	return CurrentTransitionStatesSet;
}

void UCharacterStateMachineManager::PlayReactionState(EReactionState ReactionState)
{
	switch (ReactionState)
	{
	case EReactionState::ERS_StunL:
		Multicast_SwitchState(DefaultDataAsset->ReactionStates.StunL);
		break;
	case EReactionState::ERS_StunH:
		Multicast_SwitchState(DefaultDataAsset->ReactionStates.StunH);
		break;
	case EReactionState::ERS_AirStunL:
		Multicast_SwitchState(DefaultDataAsset->ReactionStates.AirStunL);
		break;
	case EReactionState::ERS_AirStunH:
		Multicast_SwitchState(DefaultDataAsset->ReactionStates.AirStunH);
		break;
	case EReactionState::ERS_KnockDown:
		Multicast_SwitchState(DefaultDataAsset->ReactionStates.KnockDown);
		break;
	case EReactionState::ERS_KnockDownReco:
		Multicast_SwitchState(DefaultDataAsset->ReactionStates.KnockDownReco);
		break;
	case EReactionState::ERS_BlockFlinchCrouch:
		Multicast_SwitchState(DefaultDataAsset->ReactionStates.BlockFlinchCrouch);
		break;
	case EReactionState::ERS_BlockFlinchStanding:
		Multicast_SwitchState(DefaultDataAsset->ReactionStates.BlockFlinchStanding);
		break;
	case EReactionState::ERS_StunOH:
		Multicast_SwitchState(DefaultDataAsset->ReactionStates.StunOH);
		break;
	};

	CurrentReactionState = ReactionState;
}

EReactionState UCharacterStateMachineManager::GetCurrentReactionState()
{
	return CurrentReactionState;
}

AFightingCharacter* UCharacterStateMachineManager::GetFightingCharacter() const
{
	return FightingCharacter;
}

bool UCharacterStateMachineManager::SwitchState(UCombatStateDataAsset* NextState) 
{
	if (!NextState || !CombatStateList.Contains(NextState) || !FightingCharacter->IsLocallyControlled())
	{
		return false;
	}

	FightingCharacter->GetCombatManager()->bHitOpponent = false;
	CurrentState->ExitState();
	CurrentState = CombatStateMap[NextState];
	CurrentState->EnterState();
	CurrentDataAsset = NextState;
	
	
	if (UFightingCharacterDataAsset* CharacterDataAsset = Cast<UFightingCharacterDataAsset>(NextState))
	{
		FightingCharacter->GetBoxManager()->CurrentDataAsset = CharacterDataAsset;
		if (FightingCharacter->IsLocallyControlled())
		{
			FightingCharacter->GetBoxManager()->Server_InitializeBoxes(CharacterDataAsset, 0);
		}
	}
	CurrentTransitionStatesSet = NextState->TransitionStates;
	return true;
}