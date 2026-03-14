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

	
}


// Called when the game starts
void UCharacterBoxManager::BeginPlay()
{
	Super::BeginPlay();
	
	if (AFightingCharacter* Character = Cast<AFightingCharacter>(GetOwner()))
	{
		FightingCharacter = Character;
	}
	else
	{
		DEBUG_ERR("No fighting character found for BoxManager.")
	}
}


// Called every frame
void UCharacterBoxManager::TickComponent(float DeltaTime, ELevelTick TickType,
                                         FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	
}

void UCharacterBoxManager::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(UCharacterBoxManager, AttachedHitBoxes);
}

void UCharacterBoxManager::Server_InitializeBoxes_Implementation(UFightingCharacterDataAsset* BoxDataAsset)
{
	if (!BoxDataAsset)
		return;
	DisableAllBoxes();
	Server_ChangeCurrentDataAsset(BoxDataAsset);
	
	int32 CurrentHitBoxIndex = 0;
	int32 CurrentHurtBoxIndex = 0;
	int32 CurrentBlockBoxIndex = 0;

	if (!BoxDataAsset->BoxSets.IsValidIndex(0))
		return;
	
	const FBoxSet& CurrentBoxSet = BoxDataAsset->BoxSets[0];

	for (int32 i = 0; i < CurrentBoxSet.BoxInfos.Num(); ++i)
	{
		const FBoxInfo& Box = CurrentBoxSet.BoxInfos[i];
		if (Box.BoxType == EBoxType::EBT_Hurt)
			SpawnBox(Box, BoxDataAsset, i, CurrentHurtBoxIndex++);
	}
	
	for (int32 i = 0; i < CurrentBoxSet.BoxInfos.Num(); ++i)
	{
		const FBoxInfo& Box = CurrentBoxSet.BoxInfos[i];
		if (Box.BoxType == EBoxType::EBT_Hit)
			SpawnBox(Box, BoxDataAsset, i, CurrentHitBoxIndex++);
	}
	
	for (int32 i = 0; i < CurrentBoxSet.BoxInfos.Num(); ++i)
	{
		const FBoxInfo& Box = CurrentBoxSet.BoxInfos[i];
		if (Box.BoxType == EBoxType::EBT_Block)
			SpawnBox(Box, BoxDataAsset, i, CurrentBlockBoxIndex++);
	}
}


void UCharacterBoxManager::SpawnBox(const FBoxInfo& BoxInfo, UFightingCharacterDataAsset* DataAsset, int IndexInInfo, int IndexInPool)
{
	ABoxBase* Box = nullptr;
	if (BoxInfo.BoxType == EBoxType::EBT_Hit)
	{
		if (!HitBoxPool.IsValidIndex(IndexInInfo)) return;
		Box = HitBoxPool[IndexInInfo];
		AttachedHitBoxes.Add(HitBoxPool[IndexInInfo]);
	}
	else if (BoxInfo.BoxType == EBoxType::EBT_Hurt)
	{
		if (!HurtBoxPool.IsValidIndex(IndexInInfo)) return;
		Box = HurtBoxPool[IndexInInfo];
	}
	else
	{
		if (!BlockBoxPool.IsValidIndex(IndexInInfo)) return;
		Box = BlockBoxPool[IndexInInfo];
	}

	if (!Box)
		return;
	
	Box->InitializeBox(BoxInfo);
	Box->IndexInInfo = IndexInInfo;
	Box->SetActorHiddenInGame(false);
	Box->SetActorTickEnabled(true);
	Box->SetActorEnableCollision(true);
	
	Box->CurrentDataAsset = DataAsset;
	Box->SetInstigator(FightingCharacter);

	// Set Location and Size
	Box->SetBoxSize(BoxInfo.BoxSize);

	FAttachmentTransformRules Rules(EAttachmentRule::SnapToTarget, EAttachmentRule::KeepWorld, EAttachmentRule::KeepWorld, false);
	Box->AttachToComponent(FightingCharacter->GetMesh(), Rules, BoxInfo.BoneName);

	FVector AdjustedOffset(FVector::Zero());
	FVector LocalOffset = BoxInfo.LocalOffset;
	if (AdjustedOffset.IsNearlyZero()) 
	{
		AdjustedOffset = FVector(0.001f, 0.001f, 0.001f);
	}
	AdjustedOffset = GetOwner()->GetActorForwardVector() * LocalOffset.X;
	AdjustedOffset += GetOwner()->GetActorRightVector() * LocalOffset.Y;
	AdjustedOffset += GetOwner()->GetActorUpVector() * LocalOffset.Z;
	
	Box->SetActorRelativeLocation(FVector::Zero());
	Box->AddActorWorldOffset(AdjustedOffset);
}

void UCharacterBoxManager::Client_DisableBoxCollision_Implementation()
{
	DisableAllBoxes();
}

void UCharacterBoxManager::DisableAllBoxes()
{
	for (auto& HitBox: HitBoxPool)
	{
		HitBox->DisableActor();
	}
	AttachedHitBoxes.Empty();

	for (auto& HurtBox : HurtBoxPool)
	{
		HurtBox->DisableActor();
	}

	for (auto& BlockBox : BlockBoxPool)
	{
		BlockBox->DisableActor();
	}
}

void UCharacterBoxManager::SetAllHitBoxDamageActive(bool SetActive)
{
	if (AttachedHitBoxes.IsEmpty())
		return;
	
	for (AHitBox* HitBox : AttachedHitBoxes)
	{
		if (SetActive)
		{
			HitBox->EnableHitBoxDamage();
		}
		else
		{
			HitBox->DisableHitBoxDamage();
		}
	}
}

void UCharacterBoxManager::Server_CreateBoxPools_Implementation()
{
	for (int32 i = 0; i < 10; ++i)
	{
		AHurtBox* HurtBox = GetWorld()->SpawnActor<AHurtBox>(HurtBoxBP);
		HurtBox->SetOwner(GetOwner());
		HurtBox->SetActorHiddenInGame(true);
		HurtBox->SetActorTickEnabled(false);
		HurtBoxPool.Add(HurtBox);
		
		AHitBox* HitBox = GetWorld()->SpawnActor<AHitBox>(HitBoxBP);
		HitBox->SetOwner(GetOwner());
		HitBox->SetActorHiddenInGame(true);
		HitBox->SetActorTickEnabled(false);
		HitBoxPool.Add(HitBox);
		
		ABlockBox* BlockBox = GetWorld()->SpawnActor<ABlockBox>(BlockBoxBP);
		BlockBox->SetOwner(GetOwner());
		BlockBox->SetActorHiddenInGame(true);
		BlockBox->SetActorTickEnabled(false);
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
		HitBox->BoxCollider->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		HitBox->CurrentDataAsset = nullptr;
	}
	AttachedHitBoxes.Empty();

	for (auto& HurtBox : HurtBoxPool)
	{
		HurtBox->DetachFromActor(FDetachmentTransformRules::KeepWorldTransform);
		HurtBox->SetActorHiddenInGame(true);
		HurtBox->SetActorTickEnabled(false);
		HurtBox->BoxCollider->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		HurtBox->CurrentDataAsset = nullptr;
	}

	for (auto& BlockBox : BlockBoxPool)
	{
		BlockBox->DetachFromActor(FDetachmentTransformRules::KeepWorldTransform);
		BlockBox->SetActorHiddenInGame(true);
		BlockBox->SetActorTickEnabled(false);
		BlockBox->BoxCollider->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		BlockBox->CurrentDataAsset = nullptr;
	}
	
	//CONSOLE_LOG("Boxes Destroyed")
}


