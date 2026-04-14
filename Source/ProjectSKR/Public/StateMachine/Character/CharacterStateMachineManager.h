// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "StateMachine/BaseScripts/StateMachineManager.h"
#include "CharacterStateMachineManager.generated.h"

/**
 * 
 */


enum class EReactionState : uint8;
class UFightingCharacterDataAsset;
class AFightingCharacter;

UCLASS( ClassGroup="StateMachine", meta=(BlueprintSpawnableComponent) )
class PROJECTSKR_API UCharacterStateMachineManager : public UStateMachineManager
{
	GENERATED_BODY()

public:
	UCharacterStateMachineManager();
	
	virtual void BeginPlay() override;
	
	AFightingCharacter* GetFightingCharacter() const;
	
	void SwitchStateWithString(const FName& StateName);

	void SwitchToIdle();

	UFUNCTION(NetMulticast, Reliable)
	void Multicast_SwitchState(UCombatStateDataAsset* NextState);

	UFUNCTION(NetMulticast, Reliable)
	void Multicast_SwitchStateWithString(const FName& StateName);

	void SetCurrentTransitionStatesSetToIdle();
	
	virtual bool SwitchState(UCombatStateDataAsset* NextState) override;
	
	virtual bool CheckTransitionCriteria(const UFightingCharacterDataAsset* DataAsset);

	void InitializeStates();

	const TArray<UCombatStateDataAsset*>& GetCurrentTransitionStates();

	void PlayReactionState(EReactionState ReactionState);

	EReactionState GetCurrentReactionState();

	void SetReactionStateToNone();
	
private:
	UPROPERTY()
	AFightingCharacter* FightingCharacter;

	UPROPERTY(EditAnywhere)
	TArray<UCombatStateDataAsset*> CurrentTransitionStatesSet;

	EReactionState CurrentReactionState;
};
