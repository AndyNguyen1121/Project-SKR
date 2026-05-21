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
#include "DataAssets/GrabReactDataAsset.h"
#include "Net/UnrealNetwork.h"
#include "StateMachine/Character/CharacterCombatBaseState.h"


UCharacterStateMachineManager::UCharacterStateMachineManager()
{
	SetIsReplicatedByDefault(true);
}

void UCharacterStateMachineManager::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(UCharacterStateMachineManager, CurrentReactionState)
}

void UCharacterStateMachineManager::BeginPlay()
{
	Super::BeginPlay();
	
	FightingCharacter = Cast<AFightingCharacter>(GetOwner());

	if (!FightingCharacter)
	{
		DEBUG_ERR(TEXT("Cannot find CharacterStateMachineManager"));
		return;
	}

	// Make sure default state is inside the CombatStatesList
	RetrieveStates(DefaultDataAsset, CombatStateList);
	InitializeStates();
	
	if (!DefaultDataAsset)
	{
		DEBUG_ERR(TEXT("Default state is not set."));
	}
	
	GetWorld()->GetTimerManager().SetTimerForNextTick([this]()
	   {
			SwitchState(DefaultDataAsset);
		   AddTickPrerequisiteComponent(FightingCharacter->GetBoxManager());
	   });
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

void UCharacterStateMachineManager::Client_SwitchState_Implementation(UCombatStateDataAsset* NextState)
{
	SwitchState(NextState);
}

void UCharacterStateMachineManager::SetCurrentTransitionStatesSetToIdle()
{
	CurrentState->ExitState();
	CurrentTransitionStatesSet = DefaultDataAsset->TransitionStates;
}

void UCharacterStateMachineManager::Client_SwitchStateWithString_Implementation(const FName& StateName)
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
	if (ReactionState == EReactionState::ERS_None)
		return;
	
	if (DefaultDataAsset->ReactionStates.Contains(ReactionState) && DefaultDataAsset->ReactionStates[ReactionState])
	{
		Client_SwitchState(DefaultDataAsset->ReactionStates[ReactionState]);
		Server_SetCurrentReactionState(ReactionState);
	}
	else
	{
		Server_SetCurrentReactionState(EReactionState::ERS_None);
		CONSOLE_ERR(FString::Printf(TEXT("%s does not exist"), *UEnum::GetValueAsString(ReactionState)));
	}
	
}

EReactionState UCharacterStateMachineManager::GetCurrentReactionState()
{
	return CurrentReactionState;
}

void UCharacterStateMachineManager::SetReactionStateToNone()
{
	CurrentReactionState = EReactionState::ERS_None;
}

void UCharacterStateMachineManager::Server_SetCurrentReactionState_Implementation(EReactionState Reaction)
{
	CurrentReactionState = Reaction;
}

AFightingCharacter* UCharacterStateMachineManager::GetFightingCharacter() const
{
	return FightingCharacter;
}

bool UCharacterStateMachineManager::SwitchState(UCombatStateDataAsset* NextState) 
{
	if (!NextState || !CombatStateList.Contains(NextState) || !FightingCharacter->IsLocallyControlled())
	{
		DEBUG_ERR("Invalid Next State")
		return false;
	}
	FightingCharacter->ResetAttackMovementValues();
	FightingCharacter->GetCombatManager()->bHitOpponent = false;

	if (CurrentState)
	{
		CurrentState->ExitState();
	}
	CurrentState = CombatStateMap[NextState];

	// must set transition states before enter state. some scripts change to DDA on enter
	CurrentTransitionStatesSet = NextState->TransitionStates;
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
	else if (UGrabReactDataAsset* ReactDataAsset = Cast<UGrabReactDataAsset>(NextState))
	{
		FightingCharacter->GetBoxManager()->DisableAllBoxes();
	}
	
	return true;
}