// Fill out your copyright notice in the Description page of Project Settings.


#include "AnimNotifies/AnimNotifyStates/EnableHitBoxCollider.h"

#include "Boxes/HitBox.h"
#include "Characters/CharacterBoxManager.h"
#include "Characters/FightingCharacter.h"
#include "ProjectSKR/DebugMacros.h"

void UEnableHitBoxCollider::NotifyBegin(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation,
                                        float TotalDuration, const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyBegin(MeshComp, Animation, TotalDuration, EventReference);

#if WITH_EDITOR
	if (GIsEditor && !GWorld->HasBegunPlay())
	{
		return; // skip during animation preview
	}
#endif

	if (!IsValid(MeshComp) || !IsValid(MeshComp->GetOwner()))
		return;

	if (AFightingCharacter* Character = Cast<AFightingCharacter>(MeshComp->GetOwner()))
	{
		UCharacterBoxManager* BoxManager = Character->GetBoxManager();
		
		if (Character->GetBoxManager() && Character->IsLocallyControlled())
		{
			BoxManager->SetAllHitBoxDamageActive(true);

			for (AHitBox* HitBox : BoxManager->AttachedHitBoxes)
			{
				HitBox->Server_ChangeDebugColor(FColor::Red);
			}
			DEBUG_LOG("hu")
			Character->bHitOpponent = false;
		}
	}
	
}

void UEnableHitBoxCollider::NotifyTick(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation,
	float FrameDeltaTime, const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyTick(MeshComp, Animation, FrameDeltaTime, EventReference);

	if (!IsValid(MeshComp) || !IsValid(MeshComp->GetOwner()))
		return;

	if (AFightingCharacter* Character = Cast<AFightingCharacter>(MeshComp->GetOwner()))
	{
		UCharacterBoxManager* BoxManager = Character->GetBoxManager();
		
		if (Character->GetBoxManager() && Character->IsLocallyControlled())
		{
			if (BoxManager->ActiveHitboxes == 0)
			{
				BoxManager->SetAllHitBoxDamageActive(true);
				
			}
		}
	}
}

void UEnableHitBoxCollider::NotifyEnd(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation,
	const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyEnd(MeshComp, Animation, EventReference);

#if WITH_EDITOR
	if (GIsEditor && !GWorld->HasBegunPlay())
	{
		return; // skip during animation preview
	}
#endif

	if (!IsValid(MeshComp))
		return;

	if (AFightingCharacter* Character = Cast<AFightingCharacter>(MeshComp->GetOwner()))
	{
		if (!Character->IsLocallyControlled())
			return;

		UCharacterBoxManager* BoxManager = Character->GetBoxManager();
		
		if (!BoxManager)
			return;

		BoxManager->SetAllHitBoxDamageActive(false);
		for (AHitBox* HitBox : BoxManager->AttachedHitBoxes)
		{
			HitBox->Server_ChangeDebugColor(FColor::Yellow);
		}
	}

	

	
}
