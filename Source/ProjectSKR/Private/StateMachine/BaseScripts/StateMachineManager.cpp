// Fill out your copyright notice in the Description page of Project Settings.


#include "StateMachine/BaseScripts/StateMachineManager.h"
#include "DataAssets/CombatDefaultDataAsset.h"
#include "StateMachine/BaseScripts/CombatBaseState.h"
#include "DataAssets/CombatStateDataAsset.h"

// Sets default values for this component's properties
UStateMachineManager::UStateMachineManager()
{
	PrimaryComponentTick.bCanEverTick = true;
}


// Called when the game starts
void UStateMachineManager::BeginPlay()
{
	Super::BeginPlay();

	if (DefaultDataAsset)
	{
		CurrentState = NewObject<UCombatBaseState>(this, DefaultDataAsset->StateClass.Get());
		CurrentState->StateInformation = DefaultDataAsset;
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("There is no default state."));
	}
}



// Called every frame
void UStateMachineManager::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	if (CurrentState)
	{
		CurrentState->UpdateState(this);
	}
}

bool UStateMachineManager::SwitchState(UCombatStateDataAsset* NextState)
{
	return true;
}

void UStateMachineManager::RetrieveStates(UCombatStateDataAsset* State, TArray<UCombatStateDataAsset*>& StateList)
{
	if (StateList.Contains(State) || !State)
		return;
	
	StateList.Add(State);
	
	if (State->TransitionStates.Num() == 0)
		return;

	if (UCombatDefaultDataAsset* DefaultStateData = Cast<UCombatDefaultDataAsset>(State))
	{
		for (UCombatStateDataAsset* DataAsset : DefaultStateData->AdditionalStates)
		{
			RetrieveStates(DataAsset, StateList);
		}
	}
	
	for (UCombatStateDataAsset* DataAsset : State->TransitionStates)
	{
		RetrieveStates(DataAsset, StateList);
	}
}


