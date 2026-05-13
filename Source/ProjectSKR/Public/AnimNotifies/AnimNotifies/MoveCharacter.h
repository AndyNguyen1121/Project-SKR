// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimNotifies/AnimNotify.h"
#include "MoveCharacter.generated.h"

/**
 * 
 */
UCLASS()
class PROJECTSKR_API UMoveCharacter : public UAnimNotify
{
	GENERATED_BODY()
	virtual void Notify(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, const FAnimNotifyEventReference& EventReference) override;

public:
	UPROPERTY(EditAnywhere)
	float MoveX;
	UPROPERTY(EditAnywhere)
	float MoveY;
	UPROPERTY(EditAnywhere)
	float MoveZ;

	UPROPERTY(EditAnywhere)
	bool bYRelativeToCamera;

	UPROPERTY(EditAnywhere)
	bool bStopOnHit;

	UPROPERTY(EditAnywhere)
	bool bStopOnCollision;

	UPROPERTY(EditAnywhere, meta=(ToolTip = "If false, add to current velocity."))
	bool bOverrideVelocity = false;
};
