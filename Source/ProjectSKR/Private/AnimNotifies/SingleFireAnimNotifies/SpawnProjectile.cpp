// Fill out your copyright notice in the Description page of Project Settings.


#include "AnimNotifies/SingleFireAnimNotifies/SpawnProjectile.h"

#include "Characters/CharacterActionManager.h"
#include "Characters/FightingCharacter.h"

class AFightingCharacter;

void USpawnProjectile::Notify(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation,
                              const FAnimNotifyEventReference& EventReference)
{
	Super::Notify(MeshComp, Animation, EventReference);

	if (!IsValid(MeshComp) || !IsValid(MeshComp->GetOwner()))
		return;

	if (AFightingCharacter* FightingCharacter = Cast<AFightingCharacter>(MeshComp->GetOwner()))
	{
		if (!FightingCharacter->IsLocallyControlled())
			return;
		
		FightingCharacter->GetActionManager()->Server_SpawnProjectile(ProjectileClass, FightingCharacter->GetActorLocation(), FightingCharacter->GetActorRotation());
	}
}
