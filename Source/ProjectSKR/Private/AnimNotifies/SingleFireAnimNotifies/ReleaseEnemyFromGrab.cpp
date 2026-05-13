// Fill out your copyright notice in the Description page of Project Settings.


#include "AnimNotifies/SingleFireAnimNotifies/ReleaseEnemyFromGrab.h"

#include "Characters/CharacterActionManager.h"
#include "Characters/FightingCharacter.h"

void UReleaseEnemyFromGrab::Notify(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation,
                                   const FAnimNotifyEventReference& EventReference)
{
	Super::Notify(MeshComp, Animation, EventReference);

	if (!IsValid(MeshComp) || !IsValid(MeshComp->GetOwner()))
		return;

	if (AFightingCharacter* FightingCharacter = Cast<AFightingCharacter>(MeshComp->GetOwner()))
	{
		FightingCharacter->GetActionManager()->Server_ReleaseFromGrab();
		FightingCharacter->GetEnemy()->GetActionManager()->Server_ReleaseFromGrab();
	}
}
