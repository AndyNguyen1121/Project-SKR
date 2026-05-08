// Fill out your copyright notice in the Description page of Project Settings.


#include "AnimNotifies/AnimNotifyStates/EnableGrabBoxCollider.h"

#include "Boxes/GrabBox.h"
#include "Characters/CharacterBoxManager.h"
#include "Characters/FightingCharacter.h"
#include "ProjectSKR/DebugMacros.h"

class AFightingCharacter;
class UCharacterBoxManager;

void UEnableGrabBoxCollider::NotifyBegin(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation,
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
			BoxManager->SetAllGrabBoxesActive(true);

			DEBUG_ERR("Activated")

			for (AGrabBox* GrabBox : BoxManager->AttachedGrabBoxes)
			{
				GrabBox->Server_ChangeDebugColor(FColor::Green);
			}
		}
	}
	
}

void UEnableGrabBoxCollider::NotifyTick(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation,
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
			if (BoxManager->ActiveGrabBoxes == 0)
			{
				BoxManager->SetAllGrabBoxesActive(true);
				
			}
		}
	}
}

void UEnableGrabBoxCollider::NotifyEnd(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation,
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

		BoxManager->SetAllGrabBoxesActive(false);
		for (AGrabBox* GrabBox : BoxManager->AttachedGrabBoxes)
		{
			GrabBox->Server_ChangeDebugColor(FColor::Orange);
			DEBUG_ERR("Disable")
		}
	}
}
