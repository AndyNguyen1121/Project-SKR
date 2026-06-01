// Fill out your copyright notice in the Description page of Project Settings.


#include "Characters/CharacterBoxManager.h"

#include "Boxes/BlockBox.h"
#include "Boxes/BoxBase.h"
#include "Boxes/GrabBox.h"
#include "Boxes/HitBox.h"
#include "Boxes/HurtBox.h"
#include "Characters/CharacterCombatManager.h"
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
		FightingCharacterOwner = Character;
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
	DOREPLIFETIME(UCharacterBoxManager, AttachedGrabBoxes);
	DOREPLIFETIME(UCharacterBoxManager, AttachedHurtBoxes);
	DOREPLIFETIME(UCharacterBoxManager, ActiveHurtBoxes);

}

void UCharacterBoxManager::Server_InitializeBoxes_Implementation(UFightingCharacterDataAsset* BoxDataAsset, int SetIndex)
{
	DisableAllBoxes();
	
	if (!BoxDataAsset || !BoxDataAsset->BoxSets.IsValidIndex(SetIndex))
		return;
	
	CurrentDataAsset = BoxDataAsset;
	
	int32 CurrentHitBoxIndex = 0;
	int32 CurrentHurtBoxIndex = 0;
	int32 CurrentBlockBoxIndex = 0;
	int32 CurrentGrabBoxIndex = 0;
	
	const FBoxSet& CurrentBoxSet = BoxDataAsset->BoxSets[SetIndex];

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
	

	for (int32 i = 0; i < CurrentBoxSet.BoxInfos.Num(); ++i)
	{
		const FBoxInfo& Box = CurrentBoxSet.BoxInfos[i];
		if (Box.BoxType == EBoxType::EBT_Grab)
			SpawnBox(Box, BoxDataAsset, i, CurrentGrabBoxIndex++);
	}

	if (CurrentBlockBoxIndex == 0)
	{
		FightingCharacterOwner->GetCombatManager()->Server_SetBlockState(EBlockBoxType::EBBT_None);
	}
	
}


void UCharacterBoxManager::SpawnBox(const FBoxInfo& BoxInfo, UFightingCharacterDataAsset* DataAsset, int IndexInInfo, int IndexInSet)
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
		AttachedHurtBoxes.Add(HurtBoxPool[IndexInInfo]);
	}
	else if (BoxInfo.BoxType == EBoxType::EBT_Block)
	{
		if (!BlockBoxPool.IsValidIndex(IndexInInfo)) return;
		Box = BlockBoxPool[IndexInInfo];
		
		FightingCharacterOwner->GetCombatManager()->Server_SetBlockState(BoxInfo.BlockBoxType);
	}
	else
	{
		if (!GrabBoxPool.IsValidIndex(IndexInInfo)) return;
		Box = GrabBoxPool[IndexInInfo];
		AttachedGrabBoxes.Add(GrabBoxPool[IndexInInfo]);

	}

	if (!Box)
		return;
	
	//Box->InitializeBox(BoxInfo, FightingCharacterOwner, IndexInSet, IndexInInfo, DataAsset);
	Box->Server_SetBoxEnabled(true);
	Multicast_InitializeBox(Box, BoxInfo, FightingCharacterOwner, IndexInSet, IndexInInfo, DataAsset);

	if (AHurtBox* HurtBox = Cast<AHurtBox>(Box))
	{
		if (FightingCharacterOwner->GetCombatManager()->IFrames > 0)
		{
			HurtBox->Server_SetHurtBoxEnabled(false);
		}
		else
		{
			HurtBox->Server_SetHurtBoxEnabled(true);		}
	}
	
}

void UCharacterBoxManager::Multicast_DisableBox_Implementation(ABoxBase* Box)
{
	if (!IsValid(Box))
		return;
	
	Box->DisableActor();
}

void UCharacterBoxManager::Multicast_InitializeBox_Implementation(ABoxBase* Box, const FBoxInfo& BoxInfo, AFightingCharacter* Character, int IndexInSet, int IndexInInfo, UFightingCharacterDataAsset* DataAsset)
{
	if (!IsValid(Box))
		return;
	
	Box->InitializeBox(BoxInfo, Character, IndexInSet, IndexInInfo, DataAsset);
}

void UCharacterBoxManager::Multicast_DisableBoxCollision_Implementation()
{
	DisableAllBoxes();
}

void UCharacterBoxManager::DisableAllBoxes()
{
	SetAllHitBoxDamageActive(false);
	for (auto& HitBox: HitBoxPool)
	{
		HitBox->Server_SetBoxEnabled(false);
	}
	AttachedHitBoxes.Empty();

	for (auto& HurtBox : HurtBoxPool)
	{
		HurtBox->Server_SetBoxEnabled(false);
	}
	AttachedHurtBoxes.Empty();

	for (auto& BlockBox : BlockBoxPool)
	{
		BlockBox->Server_SetBoxEnabled(false);
	}

	for (auto& GrabBox : GrabBoxPool)
	{
		GrabBox->Server_SetBoxEnabled(false);
	}

	AttachedHitBoxes.Empty();
}

void UCharacterBoxManager::SetAllHitBoxDamageActive(bool SetActive)
{
	if (AttachedHitBoxes.IsEmpty())
	{
		ActiveHitboxes = 0;
		return;
	}
	
	for (AHitBox* HitBox : AttachedHitBoxes)
	{
		if (SetActive)
		{
			HitBox->EnableHitBoxDamage();
			++ActiveHitboxes;
		}
		else
		{
			HitBox->DisableHitBoxDamage();
		}
	}

	if (!SetActive)
	{
		ActiveHitboxes = 0;
	}
}

void UCharacterBoxManager::SetAllGrabBoxesActive(bool SetActive)
{
	if (AttachedGrabBoxes.IsEmpty())
	{
		ActiveGrabBoxes = 0;
		return;
	}
	
	for (AGrabBox* GrabBox : AttachedGrabBoxes)
	{
		if (SetActive)
		{
			GrabBox->Server_SetGrabBoxEnabled(true);
			++ActiveGrabBoxes;
		}
		else
		{
			GrabBox->Server_SetGrabBoxEnabled(false);

		}
	}

	if (!SetActive)
	{
		ActiveGrabBoxes = 0;
	}
}

void UCharacterBoxManager::Server_SetAllHurtBoxesActive_Implementation(bool SetActive)
{
	if (AttachedHurtBoxes.IsEmpty())
	{
		ActiveHurtBoxes = 0;
		return;
	}
	
	for (TWeakObjectPtr<AHurtBox>& HurtBox : AttachedHurtBoxes)
	{
		if (!HurtBox.IsValid())
		{
			UE_LOG(LogTemp, Warning, TEXT("Server_SetAllHurtBoxesActive: Skipping invalid HurtBox"));
			continue;
		}
		
		if (SetActive)
		{
			HurtBox->Server_SetHurtBoxEnabled(true);
			++ActiveHurtBoxes;
		}
		else
		{
			HurtBox->Server_SetHurtBoxEnabled(false);
		}
	}

	if (!SetActive)
	{
		ActiveHurtBoxes = 0;
	}
}

void UCharacterBoxManager::Client_SetAllHurtBoxesActive_Implementation(bool SetActive)
{
	//SetAllHurtBoxesActive(SetActive);
}

TArray<AActor*> UCharacterBoxManager::RetrieveBoxActors(const EBoxType BoxType)
{
	TArray<AActor*> BoxActors;

	switch (BoxType)
	{
	case EBoxType::EBT_Hit:
		{
			for (AHitBox* Box : HitBoxPool)
			{
				BoxActors.Add(Box);
			}
			break;
		}

	case EBoxType::EBT_Block:
		{
			for (ABlockBox* Box : BlockBoxPool)
			{
				BoxActors.Add(Box);
			}
			break;
		}

	case EBoxType::EBT_Hurt:
		{
			for (AHurtBox* Box : HurtBoxPool)
			{
				BoxActors.Add(Box);
			}
			break;
		}
	

	case EBoxType::EBT_Grab:
		{
			for (AGrabBox* Box : GrabBoxPool)
			{
				BoxActors.Add(Box);
			}
			break;
		}
	}

	return BoxActors;
}

void UCharacterBoxManager::ChangeCurrentBoxSetIndex(int NewIndex)
{
	if (!IsValid(FightingCharacterOwner) || !CurrentDataAsset || !CurrentDataAsset->BoxSets.IsValidIndex(NewIndex))
		return;

	Server_InitializeBoxes(CurrentDataAsset, NewIndex);
}

void UCharacterBoxManager::Server_CreateBoxPools_Implementation()
{
	for (int32 i = 0; i < 10; ++i)
	{
		AHurtBox* HurtBox = GetWorld()->SpawnActor<AHurtBox>(HurtBoxBP);
		HurtBoxPool.Add(HurtBox);
		HurtBox->SetOwner(FightingCharacterOwner);
		HurtBox->SetInstigator(FightingCharacterOwner);

		AHitBox* HitBox = GetWorld()->SpawnActor<AHitBox>(HitBoxBP);
		HitBoxPool.Add(HitBox);
		HitBox->SetOwner(FightingCharacterOwner);
		HitBox->SetInstigator(FightingCharacterOwner);

		ABlockBox* BlockBox = GetWorld()->SpawnActor<ABlockBox>(BlockBoxBP);
		BlockBoxPool.Add(BlockBox);
		BlockBox->SetOwner(FightingCharacterOwner);
		BlockBox->SetInstigator(FightingCharacterOwner);

		AGrabBox* GrabBox = GetWorld()->SpawnActor<AGrabBox>(GrabBoxBP);
		GrabBoxPool.Add(GrabBox);
		GrabBox->SetOwner(FightingCharacterOwner);
		GrabBox->SetInstigator(FightingCharacterOwner);
	}

	DisableAllBoxes();
	Multicast_DisableBoxCollision();
}

void UCharacterBoxManager::Server_ChangeCurrentDataAsset_Implementation(UFightingCharacterDataAsset* DataAsset)
{
	CurrentDataAsset = DataAsset;
}


