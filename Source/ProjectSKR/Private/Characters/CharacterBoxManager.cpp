// Fill out your copyright notice in the Description page of Project Settings.


#include "Characters/CharacterBoxManager.h"
#include "Boxes/BoxBase.h"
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

	CurrentDataAsset = BoxDataAsset;
}

void UCharacterBoxManager::SpawnHurtBoxes(const FHurtBoxSet& HurtBoxSet)
{
	for (int i = 0; i < HurtBoxSet.IndividualBoxes.Num(); ++i)
	{
		Server_SpawnHurtBox(HurtBoxSet.IndividualBoxes[i], i);
	}

}

void UCharacterBoxManager::SpawnHitBoxes(const FHitBoxSet HitBoxSet)
{
}

void UCharacterBoxManager::SpawnBlockBoxes(const FBlockBoxSet BlockBoxSet)
{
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

void UCharacterBoxManager::Server_SpawnBlockBox_Implementation(const FBlockBoxInfo& BlockBoxInfo)
{
	
}

void UCharacterBoxManager::Server_SpawnHurtBox_Implementation(const FHurtBoxInfo& HurtBoxInfo, int BoxIndex)
{

	if (!GetOwner()->HasAuthority())
    		return;
    
    // Spawn Object
	ABoxBase* Box = Cast<ABoxBase>(GetWorld()->SpawnActor(HitBoxBP));
	Box->CurrentDataAsset = CurrentDataAsset;
	Box->HurtBoxIndex = BoxIndex;
	Box->SetInstigator(FightingCharacter);
	
    // Set Location and Size
    Box->SetBoxSize(HurtBoxInfo.BoxSize);
	FVector AdjustedOffset = HurtBoxInfo.LocalOffset;
	if (AdjustedOffset.IsNearlyZero()) 
	{
		AdjustedOffset = FVector(0.001f, 0.001f, 0.001f);
	}

	FAttachmentTransformRules Rules(EAttachmentRule::SnapToTarget, EAttachmentRule::KeepWorld, EAttachmentRule::KeepWorld, false);
	Box->AttachToComponent(FightingCharacter->GetMesh(), Rules, HurtBoxInfo.BoneName);
	
	Box->SetActorRelativeLocation(AdjustedOffset);
    HurtBoxes.Add(Box);
	
}

void UCharacterBoxManager::Server_SpawnHitBox_Implementation(const FHitBoxInfo& HitBoxInfo)
{
	
}

