// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimNotifies/AnimNotify.h"
#include "SpawnProjectile.generated.h"

class AProjectile;
/**
 * 
 */
UCLASS()
class PROJECTSKR_API USpawnProjectile : public UAnimNotify
{
	GENERATED_BODY()

	virtual void Notify(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, const FAnimNotifyEventReference& EventReference) override;


public:
	UPROPERTY(EditAnywhere)
	TSubclassOf<AProjectile> ProjectileClass;
	
	UPROPERTY(EditAnywhere)
	float OffsetX;
	UPROPERTY(EditAnywhere)
	float OffsetY;
	UPROPERTY(EditAnywhere)
	float OffsetZ;

	UPROPERTY(EditAnywhere)
	bool bYRelativeToCamera;
};
