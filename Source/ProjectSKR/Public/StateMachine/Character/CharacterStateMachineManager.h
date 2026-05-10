// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Enums/FightingEnums.h"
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

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
	
	virtual void BeginPlay() override;
	
	AFightingCharacter* GetFightingCharacter() const;
	
	void SwitchStateWithString(const FName& StateName);

	void SwitchToIdle();

	UFUNCTION(Client, Reliable)
	void Client_SwitchState(UCombatStateDataAsset* NextState);

	UFUNCTION(Client, Reliable)
	void Client_SwitchStateWithString(const FName& StateName);

	void SetCurrentTransitionStatesSetToIdle();
	
	virtual bool SwitchState(UCombatStateDataAsset* NextState) override;
	
	virtual bool CheckTransitionCriteria(const UFightingCharacterDataAsset* DataAsset);

	void InitializeStates();

	const TArray<UCombatStateDataAsset*>& GetCurrentTransitionStates();

	void PlayReactionState(EReactionState ReactionState);

	EReactionState GetCurrentReactionState();

	void SetReactionStateToNone();

	UFUNCTION(Server, Reliable)
	void Server_SetCurrentReactionState(EReactionState Reaction);
	
private:
	UPROPERTY()
	AFightingCharacter* FightingCharacter;

	UPROPERTY(EditAnywhere)
	TArray<UCombatStateDataAsset*> CurrentTransitionStatesSet;

	UPROPERTY(Replicated)
	EReactionState CurrentReactionState;
};
