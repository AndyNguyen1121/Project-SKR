// Fill out your copyright notice in the Description page of Project Settings.


#include "Characters/CharacterBoxManager.h"

#include "Boxes/BlockBox.h"
#include "Boxes/BoxBase.h"
#include "Boxes/HitBox.h"
#include "Boxes/HurtBox.h"
#include "Characters/FightingCharacter.h"
#include "Components/BoxComponent.h"
#include "DataAssets/FightingCharacterDataAsset.h"
#include "Net/UnrealNetwork.h"
#include "ProjectSKR/DebugMacros.h"


// Sets default values for this component's properties
UCharacterBoxManager::UCharacterBoxManager()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	if (AFightingCharacter* Character = Cast<AFightingCharacter>(GetOwner()))
	{
		FightingCharacter = Character;
	}
	else
	{
		DEBUG_ERR("No fighting character found for InputManager.")
	}
}


// Called when the game starts
void UCharacterBoxManager::BeginPlay()
{
	Super::BeginPlay();

	
}


// Called every frame
void UCharacterBoxManager::TickComponent(float DeltaTime, ELevelTick TickType,
                                         FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	
}

void UCharacterBoxManager::Server_InitializeBoxes_Implementation(UFightingCharacterDataAsset* BoxDataAsset)
{
	Server_DestroyAllBoxes();
	Server_ChangeCurrentDataAsset(BoxDataAsset);
	
	if (BoxDataAsset->HurtBoxSets.Num() > 0)
	{
		SpawnHurtBoxes(BoxDataAsset->HurtBoxSets[0], BoxDataAsset);
	}

	if (BoxDataAsset->BlockBoxSets.Num() > 0)
	{
		SpawnBlockBoxes(BoxDataAsset->BlockBoxSets[0], BoxDataAsset);
	}

	if (BoxDataAsset->HitBoxSets.Num() > 0)
	{
		SpawnHitBoxes(BoxDataAsset->HitBoxSets[0], BoxDataAsset);
	}

	//CONSOLE_LOG("Boxes Made")
}


void UCharacterBoxManager::SpawnHurtBoxes(const FHurtBoxSet& HurtBoxSet, UFightingCharacterDataAsset* DataAsset)
{
	for (int i = 0; i < HurtBoxSet.IndividualBoxes.Num(); ++i)
	{
		if (!HurtBoxPool.IsValidIndex(i)) break;
		AHurtBox* HurtBox = HurtBoxPool[i];

		HurtBox->SetActorHiddenInGame(false);
		HurtBox->SetActorTickEnabled(true);
		HurtBox->SetActorEnableCollision(true);
		
		HurtBox->CurrentDataAsset = DataAsset;
		HurtBox->HurtBoxIndex = i;
		HurtBox->SetInstigator(FightingCharacter);
	
		// Set Location and Size
		HurtBox->SetBoxSize(HurtBoxSet.IndividualBoxes[i].BoxSize);

		FAttachmentTransformRules Rules(EAttachmentRule::SnapToTarget, EAttachmentRule::KeepWorld, EAttachmentRule::KeepWorld, false);
		HurtBox->AttachToComponent(FightingCharacter->GetMesh(), Rules, HurtBoxSet.IndividualBoxes[i].BoneName);
		FVector AdjustedOffset(FVector::Zero());
		FVector LocalOffset = HurtBoxSet.IndividualBoxes[i].LocalOffset;
		if (AdjustedOffset.IsNearlyZero()) 
		{
			AdjustedOffset = FVector(0.001f, 0.001f, 0.001f);
		}
		AdjustedOffset = GetOwner()->GetActorForwardVector() * LocalOffset.X;
		AdjustedOffset += GetOwner()->GetActorRightVector() * LocalOffset.Y;
		AdjustedOffset += GetOwner()->GetActorUpVector() * LocalOffset.Z;
		
		HurtBox->SetActorRelativeLocation(FVector::Zero());
		HurtBox->AddActorWorldOffset(AdjustedOffset);
		
	}

}

void UCharacterBoxManager::SpawnHitBoxes(const FHitBoxSet& HitBoxSet, UFightingCharacterDataAsset* DataAsset)
{
	for (int i = 0; i < HitBoxSet.IndividualBoxes.Num(); ++i)
	{
		if (!HitBoxPool.IsValidIndex(i)) break;
		AHitBox* HitBox = HitBoxPool[i];
		
		HitBox->SetActorHiddenInGame(false);
		HitBox->SetActorTickEnabled(true);
		HitBox->SetActorEnableCollision(true);
		
		HitBox->CurrentDataAsset = DataAsset;
		HitBox->HitBoxIndex = i;
		HitBox->SetInstigator(FightingCharacter);
    
		// Set Location and Size
		HitBox->SetBoxSize(HitBoxSet.IndividualBoxes[i].BoxSize);
		
		FAttachmentTransformRules Rules(EAttachmentRule::SnapToTarget, EAttachmentRule::KeepWorld, EAttachmentRule::KeepWorld, false);
		HitBox->AttachToComponent(FightingCharacter->GetMesh(), Rules, HitBoxSet.IndividualBoxes[i].BoneName);
		
		FVector AdjustedOffset(FVector::Zero());
		FVector LocalOffset = HitBoxSet.IndividualBoxes[i].LocalOffset;;
		if (AdjustedOffset.IsNearlyZero()) 
		{
			AdjustedOffset = FVector(0.001f, 0.001f, 0.001f);
		}
		AdjustedOffset = GetOwner()->GetActorForwardVector() * LocalOffset.X;
		AdjustedOffset += GetOwner()->GetActorRightVector() * LocalOffset.Y;
		AdjustedOffset += GetOwner()->GetActorUpVector() * LocalOffset.Z;
		
		HitBox->SetActorRelativeLocation(FVector::Zero());
		HitBox->AddActorWorldOffset(AdjustedOffset);
	}

}

void UCharacterBoxManager::SpawnBlockBoxes(const FBlockBoxSet& BlockBoxSet, UFightingCharacterDataAsset* DataAsset)
{
	for (int i = 0; i < BlockBoxSet.IndividualBoxes.Num(); ++i)
	{
		if (!BlockBoxPool.IsValidIndex(i)) break;
		ABlockBox* BlockBox = BlockBoxPool[i];

		BlockBox->SetActorHiddenInGame(false);
		BlockBox->SetActorTickEnabled(true);
		BlockBox->SetActorEnableCollision(true);

		
		BlockBox->CurrentDataAsset = DataAsset;
		BlockBox->BlockBoxIndex = i;
		BlockBox->SetInstigator(FightingCharacter);
    
		// Set Location and Size
		BlockBox->SetBoxSize(BlockBoxSet.IndividualBoxes[i].BoxSize);

		FAttachmentTransformRules Rules(EAttachmentRule::SnapToTarget, EAttachmentRule::KeepWorld, EAttachmentRule::KeepWorld, false);
		BlockBox->AttachToComponent(FightingCharacter->GetMesh(), Rules, BlockBoxSet.IndividualBoxes[i].BoneName);

		FVector AdjustedOffset(FVector::Zero());
		FVector LocalOffset = BlockBoxSet.IndividualBoxes[i].LocalOffset;
		if (AdjustedOffset.IsNearlyZero()) 
		{
			AdjustedOffset = FVector(0.001f, 0.001f, 0.001f);
		}
		AdjustedOffset = GetOwner()->GetActorForwardVector() * LocalOffset.X;
		AdjustedOffset += GetOwner()->GetActorRightVector() * LocalOffset.Y;
		AdjustedOffset += GetOwner()->GetActorUpVector() * LocalOffset.Z;
		
		BlockBox->SetActorRelativeLocation(FVector::Zero());
		BlockBox->AddActorWorldOffset(AdjustedOffset);

		
	}
}

void UCharacterBoxManager::Server_CreateBoxPools_Implementation()
{
	for (int32 i = 0; i < 10; ++i)
	{
		AHitBox* HitBox = GetWorld()->SpawnActor<AHitBox>(HitBoxBP);
		HitBox->SetActorHiddenInGame(true);
		HitBox->SetActorTickEnabled(false);
		HitBox->SetActorEnableCollision(false);
		HitBoxPool.Add(HitBox);

		AHurtBox* HurtBox = GetWorld()->SpawnActor<AHurtBox>(HurtBoxBP);
		HurtBox->SetActorHiddenInGame(true);
		HurtBox->SetActorTickEnabled(false);
		HurtBox->SetActorEnableCollision(false);
		HurtBoxPool.Add(HurtBox);

		ABlockBox* BlockBox = GetWorld()->SpawnActor<ABlockBox>(BlockBoxBP);
		BlockBox->SetActorHiddenInGame(true);
		BlockBox->SetActorTickEnabled(false);
		BlockBox->SetActorEnableCollision(false);
		BlockBoxPool.Add(BlockBox);
		
	}
}

void UCharacterBoxManager::Server_ChangeCurrentDataAsset_Implementation(UFightingCharacterDataAsset* DataAsset)
{
	CurrentDataAsset = DataAsset;
}


void UCharacterBoxManager::Server_DestroyAllBoxes_Implementation()
{
	for (auto& HitBox: HitBoxPool)
	{
		HitBox->DetachFromActor(FDetachmentTransformRules::KeepWorldTransform);
		HitBox->SetActorHiddenInGame(true);
		HitBox->SetActorTickEnabled(false);
		HitBox->SetActorEnableCollision(false);
		HitBox->CurrentDataAsset = nullptr;
	}

	for (auto& HurtBox : HurtBoxPool)
	{
		HurtBox->DetachFromActor(FDetachmentTransformRules::KeepWorldTransform);
		HurtBox->SetActorHiddenInGame(true);
		HurtBox->SetActorTickEnabled(false);
		HurtBox->SetActorEnableCollision(false);
		HurtBox->CurrentDataAsset = nullptr;
	}

	for (auto& BlockBox : BlockBoxPool)
	{
		BlockBox->DetachFromActor(FDetachmentTransformRules::KeepWorldTransform);
		BlockBox->SetActorHiddenInGame(true);
		BlockBox->SetActorTickEnabled(false);
		BlockBox->SetActorEnableCollision(false);
		BlockBox->CurrentDataAsset = nullptr;
	}

	//CONSOLE_LOG("Boxes Destroyed")
}


