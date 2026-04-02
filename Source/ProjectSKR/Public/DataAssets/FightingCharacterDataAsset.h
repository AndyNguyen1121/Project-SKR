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
enum class EBoxType : uint8;

USTRUCT()
struct FMultiBindInput
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere)
	TArray<EInputType> ValidInputs;
};

USTRUCT()
struct FNormalAttributes
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere)
	float NormalKnockUp;

	UPROPERTY(EditAnywhere)
	int NormalStunDuration;

	UPROPERTY(EditAnywhere)
	float NormalKnockbackDistance;

	UPROPERTY(EditAnywhere, meta=(Units="s"))
	float NormalKnockbackDuration;
};

USTRUCT()
struct FBlockAttributes
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere)
	float BlockKnockUp;

	UPROPERTY(EditAnywhere, Category=Block)
	int BlockStunDuration;

	UPROPERTY(EditAnywhere, Category=Block)
	float BlockingKnockbackDistance;

	UPROPERTY(EditAnywhere, Category=Block, meta=(Units="s"))
	float BlockingKnockbackDuration;
};

USTRUCT()
struct FAerialAttributes
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere)
	float AerialKnockUp;

	UPROPERTY(EditAnywhere, Category=Block)
	int AerialStunDuration;

	UPROPERTY(EditAnywhere, Category=Block)
	float AerialKnockbackDistance;

	UPROPERTY(EditAnywhere, Category=Block, meta=(Units="s"))
	float AerialKnockbackDuration;
};

USTRUCT(BlueprintType)
struct FAttackAttributes
{
	GENERATED_BODY()
	
	UPROPERTY(EditAnywhere)
	EHitBoxType HitBoxType;
	
	UPROPERTY(EditAnywhere)
	TSubclassOf<UDamageType> DamageType;

	UPROPERTY(EditAnywhere, meta=(Bitmask, BitmaskEnum = ESpecialAttributes))
	int32 Attributes;

	UPROPERTY(EditAnywhere)
	float Damage;

	UPROPERTY(EditAnywhere)
	int ComboAddition;

	UPROPERTY(EditAnywhere)
	int ComboStarter;

	UPROPERTY(EditAnywhere)
	FNormalAttributes AttributesAgainstGrounded;

	UPROPERTY(EditAnywhere)
	FBlockAttributes AttributesAgainstBlocks;

	UPROPERTY(EditAnywhere)
	FAerialAttributes AttributesAgainstAerials;
};

USTRUCT(BlueprintType)
struct FBoxInfo
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere)
	EBoxType BoxType;

	UPROPERTY(EditAnywhere, meta=(EditCondition = "BoxType == EBoxType::EBT_Block", EditConditionHides))
	EBlockBoxType BlockBoxType;
	
	UPROPERTY(EditAnywhere, Category=AttackInfo, meta=(EditCondition = "BoxType == EBoxType::EBT_Hit", EditConditionHides))
	FAttackAttributes AttackAttributes;
	
	UPROPERTY(EditAnywhere)
	FVector BoxSize;
	
	UPROPERTY(EditAnywhere)
	FVector LocalOffset;
	
	UPROPERTY(EditAnywhere, meta=(GetOptions="GetBoneNames", ShowOnlyInnerProperties))
	FName BoneName;
};

USTRUCT()
struct FBoxSet
{
	GENERATED_BODY()
	
	UPROPERTY(EditAnywhere)
	TArray<FBoxInfo> BoxInfos;
};

UCLASS()
class PROJECTSKR_API UFightingCharacterDataAsset : public UCombatStateDataAsset
{
	GENERATED_BODY()
protected:
	UFightingCharacterDataAsset();

public:
	UPROPERTY(EditAnywhere, Category=Inputs, meta=(EditCondition = "bUseMultiBindInputs == true", EditConditionHides))
	TArray<FMultiBindInput> RequiredMultiBindInputs; 
	
	UPROPERTY(EditAnywhere, Category=Inputs, meta=(EditCondition = "bUseMultiBindInputs == false", EditConditionHides))
	TArray<EInputType> RequiredInputs;

	UPROPERTY(EditAnywhere, Category=Inputs)
	TArray<EInputType> InputExemptions;

	UPROPERTY(EditAnywhere, Category=Inputs, meta=(ToolTip="Use to allow for different combinations of inputs (i.e. [Block + Up] or [Block + Neutral])"))
	bool bUseMultiBindInputs;

	UPROPERTY(EditAnywhere, Category=Inputs)
	int FrameInputWindow;
	
	UPROPERTY(EditAnywhere, Category=Criteria)
	bool bRequireGrounded = true;

	UPROPERTY(EditAnywhere, Category=Criteria)
	bool bRequireBlocking = false;

	UPROPERTY(EditAnywhere, Category=SetFlags)
	bool bCanMove;

	UPROPERTY(EditAnywhere, Category=SetFlags)
	bool bCanRotate;

	UPROPERTY(EditAnywhere, Category=SetFlags)
	bool bIsPerformingAction = true;

	UPROPERTY(EditAnywhere, Category=SetFlags)
	bool bCanJump = false;

	UPROPERTY(EditAnywhere, Category="Boxes [DON'T ADD OR REMOVE AT RUNTIME! ]")
	TArray<FBoxSet> BoxSets;
	
	UPROPERTY(EditAnywhere, Category="For DefaultDataAsset Only", meta=(ToolTip="Only DefaultDataAsset requires this component.", EditCondition = "AnimMontage == nullptr", EditConditionHides))
	USkeleton* SkeletalMesh;

	UPROPERTY(EditAnywhere)
	int32 HitstopFrames;
	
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


