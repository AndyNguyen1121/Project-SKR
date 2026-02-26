// Fill out your copyright notice in the Description page of Project Settings.


#include "AnimNotifies/EnableHitBoxCollider.h"

#include "Characters/CharacterBoxManager.h"
#include "Characters/FightingCharacter.h"
#include "ProjectSKR/DebugMacros.h"

void UEnableHitBoxCollider::NotifyBegin(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation,
                                        float TotalDuration, const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyBegin(MeshComp, Animation, TotalDuration, EventReference);

	if (!IsValid(MeshComp) || !IsValid(MeshComp->GetOwner()))
		return;

	if (AFightingCharacter* Character = Cast<AFightingCharacter>(MeshComp->GetOwner()))
	{
		FightingCharacter = Character;

		if (FightingCharacter->GetBoxManager())
		{
			FightingCharacter->GetBoxManager()->SetAllHitBoxDamageActive(true);
		}
		
	}
}

void UEnableHitBoxCollider::NotifyTick(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation,
	float FrameDeltaTime, const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyTick(MeshComp, Animation, FrameDeltaTime, EventReference);
}

void UEnableHitBoxCollider::NotifyEnd(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation,
	const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyEnd(MeshComp, Animation, EventReference);

	if (!BoxManager)
		return;

	BoxManager->SetAllHitBoxDamageActive(false);
}
