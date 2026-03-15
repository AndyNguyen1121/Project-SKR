// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimNotifies/AnimNotifyState.h"
#include "Kismet/KismetMathLibrary.h"
#include "AttackMovement.generated.h"

class AFightingCharacter;
/**
 * 
 */
UCLASS()
class PROJECTSKR_API UAttackMovement : public UAnimNotifyState
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere)
	float MoveX;

	UPROPERTY(EditAnywhere)
	float MoveY;

	UPROPERTY(EditAnywhere)
	float MoveZ;

	UPROPERTY(EditAnywhere)
	TEnumAsByte<EEasingFunc::Type> Easing;

private:
	AFightingCharacter* FightingCharacter;

	virtual void NotifyBegin(USkeletalMeshComponent * MeshComp, UAnimSequenceBase * Animation, float TotalDuration, const FAnimNotifyEventReference& EventReference) override;
	virtual void NotifyTick(USkeletalMeshComponent * MeshComp, UAnimSequenceBase * Animation, float FrameDeltaTime, const FAnimNotifyEventReference& EventReference) override;
	virtual void NotifyEnd(USkeletalMeshComponent * MeshComp, UAnimSequenceBase * Animation, const FAnimNotifyEventReference& EventReference) override;
};
