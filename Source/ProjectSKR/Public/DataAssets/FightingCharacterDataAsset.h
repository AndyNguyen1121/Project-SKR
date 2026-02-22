// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "DataAssets/CombatStateDataAsset.h"
#include "Engine/DataAsset.h"
#include "Enums/FightingEnums.h"
#include "FightingCharacterDataAsset.generated.h"

/**
 * 
 */

enum class EHitBoxType : uint8;
struct FBoxInfo;
enum class EInputType : uint8;


USTRUCT()
struct FBoxInfo
{
	GENERATED_BODY()
	
	UPROPERTY(EditAnywhere)
	FVector BoxSize;

	UPROPERTY(EditAnywhere)
	FVector LocalOffset;
	
	UPROPERTY(EditAnywhere, meta=(GetOptions="GetBoneNames", ShowOnlyInnerProperties))
	FName BoneName;
};

USTRUCT()
struct FHitBoxInfo : public FBoxInfo
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere)
	EHitBoxType HitBoxType;
};

USTRUCT()
struct FHurtBoxInfo : public FBoxInfo
{
	GENERATED_BODY()
	
};

USTRUCT()
struct FBlockBoxInfo : public FBoxInfo
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere)
	EBlockBoxType BlockBoxType;
};

USTRUCT()
struct FBoxSet
{
	GENERATED_BODY()
	
};

USTRUCT()
struct FHitBoxSet : public FBoxSet
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere)
	TArray<FHitBoxInfo> IndividualBoxes;
};

USTRUCT()
struct FHurtBoxSet : public FBoxSet
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere)
	TArray<FHurtBoxInfo> IndividualBoxes;
};

USTRUCT()
struct FBlockBoxSet : public FBoxSet
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere)
	TArray<FBlockBoxInfo> IndividualBoxes;
};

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
	
	UPROPERTY(EditAnywhere, Category=Inputs, meta=(EditCondition = "bRequireDirectionalInput == true", EditConditionHides))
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

	UPROPERTY(EditAnywhere, Category="Boxes [DON'T ADD OR REMOVE AT RUNTIME! ] |HitBox")
	TArray<FHitBoxSet> HitBoxSets;

	UPROPERTY(EditAnywhere, Category="Boxes [DON'T ADD OR REMOVE AT RUNTIME! ] |HurtBox")
	TArray<FHurtBoxSet> HurtBoxSets;

	UPROPERTY(EditAnywhere, Category="Boxes [DON'T ADD OR REMOVE AT RUNTIME! ] |BlockBox")
	TArray<FBlockBoxSet> BlockBoxSets;

	UPROPERTY(EditAnywhere, Category="For DefaultDataAsset Only", meta=(ToolTip="Only DefaultDataAsset requires this component.", EditCondition = "AnimMontage == nullptr", EditConditionHides))
	USkeleton* SkeletalMesh;
	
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

			SkeletalMesh = AnimMontage->GetSkeleton();
		}
		else if (SkeletalMesh)
		{
			const FReferenceSkeleton& ReferenceSkeleton = SkeletalMesh->GetReferenceSkeleton();
			
			for (int32 i = 0; i < ReferenceSkeleton.GetNum(); ++i)
			{
				BoneNames.Add(ReferenceSkeleton.GetBoneName(i).ToString());
			}
		}
		
		return BoneNames;
	}

	
};


