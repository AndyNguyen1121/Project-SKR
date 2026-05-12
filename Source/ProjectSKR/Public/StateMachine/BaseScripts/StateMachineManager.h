// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "StateMachineManager.generated.h"

class UGrabReactDataAsset;
class UFightingCharacterDataAsset;
class UCombatDefaultDataAsset;
class UCombatStateDataAsset;
class UAnimMontage;
class UCombatBaseState;

UCLASS( ClassGroup="StateMachine", meta=(BlueprintSpawnableComponent) )
class PROJECTSKR_API UStateMachineManager : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UStateMachineManager();
	
	// Called when the game starts
	virtual void BeginPlay() override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat States")
	UCombatDefaultDataAsset* DefaultDataAsset;

	UPROPERTY(VisibleAnywhere)
	UCombatStateDataAsset* GrabAttackDataAsset;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	UCombatBaseState* CurrentState;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	UCombatStateDataAsset* CurrentDataAsset;


public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	UFUNCTION(BlueprintCallable)
	virtual bool SwitchState(UCombatStateDataAsset* NextState);

protected:
	void RetrieveStates(UCombatStateDataAsset* State, TArray<UCombatStateDataAsset*>& StateList);

	void RetrieveReactionStates(UCombatDefaultDataAsset* State, TArray<UCombatStateDataAsset*>& StateList);

	UPROPERTY(EditAnywhere, meta=(AllowPrivateAccess = "true"), Category="Combat States")
	TArray<UCombatStateDataAsset*> CombatStateList;

	UPROPERTY()
	TMap<UCombatStateDataAsset*, UCombatBaseState*> CombatStateMap;
	
};


