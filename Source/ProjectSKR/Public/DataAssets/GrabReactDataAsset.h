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

	UPROPERTY(EditAnywhere, meta=(GetOptions="GetBoneNames", ShowOnlyInnerProperties))
	FName AttachmentBone;

	UFUNCTION()
	TArray<FString> GetBoneNames()
	{
		TArray<FString> BoneNames;

		if (AnimMontage)
		{
			const FReferenceSkeleton& ReferenceSkeleton = AnimMontage->GetSkeleton()->GetReferenceSkeleton();

			for (int32 i = 0; i < ReferenceSkeleton.GetNum(); ++i)
			{
				BoneNames.Add(ReferenceSkeleton.GetBoneName(i).ToString());
			}
		}
		return BoneNames;
	}
};
