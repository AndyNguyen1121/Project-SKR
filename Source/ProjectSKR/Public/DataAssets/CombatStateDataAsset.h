// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "CombatStateDataAsset.generated.h"

class UCombatBaseState;
class UCombatStateTemplate;

/**
 * 
 */

UCLASS()
class PROJECTSKR_API UCombatStateDataAsset : public UDataAsset
{
	GENERATED_BODY()
public:
	UCombatStateDataAsset();
	
	UPROPERTY(EditAnywhere,  Category=AttackAttributes)
	float Damage;

	UPROPERTY(EditAnywhere)
	TArray<UCombatStateDataAsset*> TransitionStates;

	UPROPERTY(EditAnywhere)
	TSubclassOf<UCombatBaseState> StateClass;
	
	UPROPERTY(EditAnywhere)
	UAnimMontage* AnimMontage;
};
