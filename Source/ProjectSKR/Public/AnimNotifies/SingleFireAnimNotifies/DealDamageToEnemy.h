// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimNotifies/AnimNotify.h"
#include "DealDamageToEnemy.generated.h"

enum class EReactionState : uint8;
/**
 * 
 */
UCLASS()
class PROJECTSKR_API UDealDamageToEnemy : public UAnimNotify
{
	GENERATED_BODY()

	UDealDamageToEnemy();
	virtual void Notify(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, const FAnimNotifyEventReference& EventReference) override;

public:
	UPROPERTY(EditAnywhere)
	float Damage;

	UPROPERTY(EditAnywhere)
	EReactionState HitReaction;

	UPROPERTY(EditAnywhere)
	float KnockBackForce;

	UPROPERTY(EditAnywhere)
	float KnockUpForce;
	
	UPROPERTY(EditAnywhere)
	int32 StunFrames;
};
