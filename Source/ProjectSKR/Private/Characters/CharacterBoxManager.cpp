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

void UCharacterBoxManager::InitializeBoxes(const UFightingCharacterDataAsset* BoxDataAsset)
{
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
	if (GetOwner()->HasAuthority())
	{
		for (const FHurtBoxInfo& Info : HurtBoxSet.IndividualBoxes)
		{
			Server_SpawnHurtBox_Implementation(Info);
		}
	}
}

void UCharacterBoxManager::SpawnHitBoxes(const FHitBoxSet HitBoxSet)
{
}

void UCharacterBoxManager::SpawnBlockBoxes(const FBlockBoxSet BlockBoxSet)
{
}

void UCharacterBoxManager::Server_SpawnBlockBox_Implementation(const FBlockBoxInfo& BlockBoxInfo)
{
	if (!GetOwner()->HasAuthority())
		return;

	ABoxBase* Box = Cast<ABoxBase>(GetWorld()->SpawnActor(HitBox));
	Box->BoneName = BlockBoxInfo.BoneName;
	Box->SetInstigator(FightingCharacter);
	FAttachmentTransformRules Rules(EAttachmentRule::SnapToTarget, EAttachmentRule::SnapToTarget, EAttachmentRule::KeepWorld, true);
	Box->AttachToComponent(FightingCharacter->GetMesh(), Rules, BlockBoxInfo.BoneName);
	Box->BoxCollider->SetBoxExtent(BlockBoxInfo.BoxSize);
}

void UCharacterBoxManager::Server_SpawnHurtBox_Implementation(const FHurtBoxInfo& HurtBoxInfo)
{
	if (!GetOwner()->HasAuthority())
		return;
	
	ABoxBase* Box = Cast<ABoxBase>(GetWorld()->SpawnActor(HitBox));
	Box->BoneName = HurtBoxInfo.BoneName;
	Box->SetInstigator(FightingCharacter);
	FAttachmentTransformRules Rules(EAttachmentRule::SnapToTarget, EAttachmentRule::SnapToTarget, EAttachmentRule::KeepWorld, true);
	Box->AttachToComponent(FightingCharacter->GetMesh(), Rules, HurtBoxInfo.BoneName);
	Box->SetBoxSize(HurtBoxInfo.BoxSize);
}

void UCharacterBoxManager::Server_SpawnHitBox_Implementation(const FHitBoxInfo& HitBoxInfo)
{
	if (!GetOwner()->HasAuthority())
		return;

	
	FName BoneName("Hand_L");
	ABoxBase* Box = Cast<ABoxBase>(GetWorld()->SpawnActor(HitBox));
	Box->BoneName = BoneName;
	Box->SetInstigator(FightingCharacter);
	FAttachmentTransformRules Rules(EAttachmentRule::SnapToTarget, EAttachmentRule::SnapToTarget, EAttachmentRule::KeepWorld, true);
	Box->AttachToComponent(FightingCharacter->GetMesh(), Rules, BoneName);
	Box->BoxCollider->SetBoxExtent(HitBoxInfo.BoxSize);
	DEBUG_ERR(GetOwner()->GetName())
}

