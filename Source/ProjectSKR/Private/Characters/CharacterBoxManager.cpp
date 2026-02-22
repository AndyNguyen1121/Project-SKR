// Fill out your copyright notice in the Description page of Project Settings.


#include "Characters/CharacterBoxManager.h"

#include "Boxes/BlockBox.h"
#include "Boxes/BoxBase.h"
#include "Boxes/HitBox.h"
#include "Boxes/HurtBox.h"
#include "Characters/FightingCharacter.h"
#include "Components/BoxComponent.h"
#include "DataAssets/FightingCharacterDataAsset.h"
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

void UCharacterBoxManager::InitializeBoxes(UFightingCharacterDataAsset* BoxDataAsset)
{
	Server_DestroyAllBoxes();
	Server_ChangeCurrentDataAsset(BoxDataAsset);
	if (BoxDataAsset->HurtBoxSets.Num() > 0)
	{
		SpawnHurtBoxes(BoxDataAsset->HurtBoxSets[0]);
		
	}

	if (BoxDataAsset->BlockBoxSets.Num() > 0)
	{
		SpawnBlockBoxes(BoxDataAsset->BlockBoxSets[0]);
	}

	if (BoxDataAsset->HitBoxSets.Num() > 0)
	{
		SpawnHitBoxes(BoxDataAsset->HitBoxSets[0]);
	}
}

void UCharacterBoxManager::SpawnHurtBoxes(const FHurtBoxSet& HurtBoxSet)
{
	for (int i = 0; i < HurtBoxSet.IndividualBoxes.Num(); ++i)
	{
		Server_SpawnHurtBox(HurtBoxSet.IndividualBoxes[i], i);
	}

}

void UCharacterBoxManager::SpawnHitBoxes(const FHitBoxSet& HitBoxSet)
{
	for (int i = 0; i < HitBoxSet.IndividualBoxes.Num(); ++i)
	{
		Server_SpawnHitBox(HitBoxSet.IndividualBoxes[i], i);
	}
}

void UCharacterBoxManager::SpawnBlockBoxes(const FBlockBoxSet& BlockBoxSet)
{
	for (int i = 0; i < BlockBoxSet.IndividualBoxes.Num(); ++i)
	{
		Server_SpawnBlockBox(BlockBoxSet.IndividualBoxes[i], i);
	}
}

void UCharacterBoxManager::Server_ChangeCurrentDataAsset_Implementation(UFightingCharacterDataAsset* DataAsset)
{
	CurrentDataAsset = DataAsset;
}


void UCharacterBoxManager::Server_DestroyAllBoxes_Implementation()
{
	for (TWeakObjectPtr<AActor> HitBox : HitBoxes)
	{
		if (HitBox.IsValid())
			HitBox->Destroy();
	}

	for (TWeakObjectPtr<AActor> HurtBox : HurtBoxes)
	{
		if (HurtBox.IsValid())
			HurtBox->Destroy();
	}

	for (TWeakObjectPtr<AActor> BlockBox : BlockBoxes)
	{
		if (BlockBox.IsValid())
			BlockBox->Destroy();
	}

	HitBoxes.Empty();
	HurtBoxes.Empty();
	BlockBoxes.Empty();
}

void UCharacterBoxManager::Server_SpawnBlockBox_Implementation(const FBlockBoxInfo& BlockBoxInfo, int BoxIndex)
{
	if (!GetOwner()->HasAuthority())
		return;
    
	// Spawn Object
	ABlockBox* BlockBox = Cast<ABlockBox>(GetWorld()->SpawnActor(BlockBoxBP));
	BlockBox->CurrentDataAsset = CurrentDataAsset;
	BlockBox->BlockBoxIndex = BoxIndex;
	BlockBox->SetInstigator(FightingCharacter);
	
	// Set Location and Size
	BlockBox->SetBoxSize(BlockBoxInfo.BoxSize);
	FVector AdjustedOffset = BlockBoxInfo.LocalOffset;
	if (AdjustedOffset.IsNearlyZero()) 
	{
		AdjustedOffset = FVector(0.001f, 0.001f, 0.001f);
	}

	FAttachmentTransformRules Rules(EAttachmentRule::SnapToTarget, EAttachmentRule::KeepWorld, EAttachmentRule::KeepWorld, false);
	BlockBox->AttachToComponent(FightingCharacter->GetMesh(), Rules, BlockBoxInfo.BoneName);
	
	BlockBox->SetActorRelativeLocation(AdjustedOffset);
	BlockBoxes.Add(BlockBox);
}

void UCharacterBoxManager::Server_SpawnHurtBox_Implementation(const FHurtBoxInfo& HurtBoxInfo, int BoxIndex)
{

	if (!GetOwner()->HasAuthority())
    		return;
    
    // Spawn Object
	AHurtBox* HurtBox = Cast<AHurtBox>(GetWorld()->SpawnActor(HurtBoxBP));
	HurtBox->CurrentDataAsset = CurrentDataAsset;
	HurtBox->HurtBoxIndex = BoxIndex;
	HurtBox->SetInstigator(FightingCharacter);
	
    // Set Location and Size
    HurtBox->SetBoxSize(HurtBoxInfo.BoxSize);
	FVector AdjustedOffset = HurtBoxInfo.LocalOffset;
	if (AdjustedOffset.IsNearlyZero()) 
	{
		AdjustedOffset = FVector(0.001f, 0.001f, 0.001f);
	}

	FAttachmentTransformRules Rules(EAttachmentRule::SnapToTarget, EAttachmentRule::KeepWorld, EAttachmentRule::KeepWorld, false);
	HurtBox->AttachToComponent(FightingCharacter->GetMesh(), Rules, HurtBoxInfo.BoneName);
	
	HurtBox->SetActorRelativeLocation(AdjustedOffset);
    HurtBoxes.Add(HurtBox);
	
}

void UCharacterBoxManager::Server_SpawnHitBox_Implementation(const FHitBoxInfo& HitBoxInfo, int BoxIndex)
{
	if (!GetOwner()->HasAuthority())
		return;
    
	// Spawn Object
	AHitBox* HitBox = Cast<AHitBox>(GetWorld()->SpawnActor(HitBoxBP));
	HitBox->CurrentDataAsset = CurrentDataAsset;
	HitBox->HitBoxIndex = BoxIndex;
	HitBox->SetInstigator(FightingCharacter);
	
	// Set Location and Size
	HitBox->SetBoxSize(HitBoxInfo.BoxSize);
	FVector AdjustedOffset = HitBoxInfo.LocalOffset;
	if (AdjustedOffset.IsNearlyZero()) 
	{
		AdjustedOffset = FVector(0.001f, 0.001f, 0.001f);
	}

	FAttachmentTransformRules Rules(EAttachmentRule::SnapToTarget, EAttachmentRule::KeepWorld, EAttachmentRule::KeepWorld, false);
	HitBox->AttachToComponent(FightingCharacter->GetMesh(), Rules, HitBoxInfo.BoneName);
	
	HitBox->SetActorRelativeLocation(AdjustedOffset);
	HitBoxes.Add(HitBox);
}

