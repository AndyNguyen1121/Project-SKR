// Fill out your copyright notice in the Description page of Project Settings.


#include "AnimNotifies/AnimNotifyStates/ActivateAttackCancelWindow.h"

#include "Characters/CharacterCombatManager.h"
#include "Characters/FightingCharacter.h"

void UActivateAttackCancelWindow::NotifyBegin(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation,
                                              float TotalDuration, const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyBegin(MeshComp, Animation, TotalDuration, EventReference);

	if (!IsValid(MeshComp) || !IsValid(MeshComp->GetOwner()))
		return;

	if (AFightingCharacter* FightingCharacter = Cast<AFightingCharacter>(MeshComp->GetOwner()))
	{
		if (FightingCharacter->IsLocallyControlled())
		{
			FightingCharacter->GetCombatManager()->bAttackCancelWindowActive = true;
		}
	}
}

void UActivateAttackCancelWindow::NotifyTick(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation,
	float FrameDeltaTime, const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyTick(MeshComp, Animation, FrameDeltaTime, EventReference);
}

void UActivateAttackCancelWindow::NotifyEnd(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation,
	const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyEnd(MeshComp, Animation, EventReference);

	if (!IsValid(MeshComp) || !IsValid(MeshComp->GetOwner()))
		return;

	if (AFightingCharacter* FightingCharacter = Cast<AFightingCharacter>(MeshComp->GetOwner()))
	{
		if (FightingCharacter->IsLocallyControlled())
		{
			FightingCharacter->GetCombatManager()->bAttackCancelWindowActive = false;
		}
	}
}
