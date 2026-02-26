// Fill out your copyright notice in the Description page of Project Settings.


#include "StateMachine/Character/CharacterStateMachineManager.h"
#include "DataAssets/CombatDefaultDataAsset.h"
#include "Characters/CharacterInputManager.h"
#include "Characters/FightingCharacter.h"
#include "DataAssets/CombatStateDataAsset.h"
#include "ProjectSKR/DebugMacros.h"
#include "GameFramework/PawnMovementComponent.h"
#include "Characters/CharacterBoxManager.h"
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
		CurrentState->EnterState(this);
	}
	else
	{
		DEBUG_ERR(TEXT("Default state is not set."));
	}
}

bool UCharacterStateMachineManager::CheckTransitionCriteria(const UFightingCharacterDataAsset* DataAsset)
{
	UCharacterInputManager* InputManager = FightingCharacter->GetInputManager();
	
	if (FightingCharacter && DataAsset)
	{
		// Check if currently doing something
		if (FightingCharacter->bIsPerformingAction)
		{
			return false;
		}

		// Grounded Criteria
		const bool bIsGrounded = !FightingCharacter->GetMovementComponent()->IsFalling();
		if (DataAsset->bRequireGrounded != bIsGrounded)
		{
			return false;
		}

		// Check inputs
		if (!InputManager->CheckInputsInBuffer(DataAsset->RequiredInputs, DataAsset->FrameInputWindow))
		{
			return false;
		}
		
	}
	else
	{
		
		return false;
	}

	// Check directional input
	if (DataAsset->bRequireDirectionalInput && (DataAsset->RequiredLocalMovementDirection != InputManager->LocalMovementDirection))
	{
		return false;
	}
	
	DEBUG_LOG("Transitioning")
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
			DEBUG_LOG(ClassName + " is not a combat state.")
		}
	}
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
	CurrentState->ExitState(this);
	CurrentState = CombatStateMap[NextState];
	CurrentState->EnterState(this);

	CurrentDataAsset = NextState;
	
	
	if (UFightingCharacterDataAsset* CharacterDataAsset = Cast<UFightingCharacterDataAsset>(NextState))
	{
		FightingCharacter->GetBoxManager()->CurrentDataAsset = CharacterDataAsset;

		if (FightingCharacter->IsLocallyControlled())
		{
			FightingCharacter->GetBoxManager()->Server_InitializeBoxes(CharacterDataAsset);
		}
		CONSOLE_ERR(TEXT("State Name: %s"), *CharacterDataAsset->GetFName().ToString());
	}
	
	return true;
}