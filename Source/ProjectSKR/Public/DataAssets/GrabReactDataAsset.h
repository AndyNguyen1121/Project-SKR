// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CombatStateDataAsset.h"
#include "GrabReactDataAsset.generated.h"

/**
 * 
 */
UCLASS()
class PROJECTSKR_API UGrabReactDataAsset : public UCombatStateDataAsset
{
	GENERATED_BODY()

	UGrabReactDataAsset();
public:
	UPROPERTY(EditAnywhere)
	FVector GrabBoneOffset;

	UPROPERTY(EditAnywhere)
	FRotator RotationOffset;
};
