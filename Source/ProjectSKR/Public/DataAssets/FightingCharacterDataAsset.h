// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "DataAssets/CombatStateDataAsset.h"
#include "Engine/DataAsset.h"
#include "FightingCharacterDataAsset.generated.h"

/**
 * 
 */

enum class EInputType : uint8;

UCLASS()
class PROJECTSKR_API UFightingCharacterDataAsset : public UCombatStateDataAsset
{
	GENERATED_BODY()
protected:
	UFightingCharacterDataAsset();

public:
	UPROPERTY(EditAnywhere, Category=Inputs)
	TArray<EInputType> RequiredInputs;

	UPROPERTY(EditAnywhere, Category=Inputs)
	int FrameInputWindow;

	UPROPERTY(EditAnywhere, Category=Inputs)
	bool bRequireDirectionalInput;
	
	UPROPERTY(EditAnywhere, Category=Inputs, meta=(EditCondition = "bRequireDirectionalInput == true") )
	FVector2D RequiredLocalMovementDirection;

	UPROPERTY(EditAnywhere, Category=Criteria)
	bool bRequireGrounded = true;

	UPROPERTY(EditAnywhere, Category=SetFlags)
	bool bCanMove;

	UPROPERTY(EditAnywhere, Category=SetFlags)
	bool bCanRotate;

	UPROPERTY(EditAnywhere, Category=SetFlags)
	bool bIsPerformingAction = true;

	UPROPERTY(EditAnywhere, Category=SetFlags)
	bool bCanJump = false;
	
	UPROPERTY(EditAnywhere, Category=AttackAttributes)
	TSubclassOf<UDamageType> DamageType;
};
