// Fill out your copyright notice in the Description page of Project Settings.


#include "AnimNotifies/SingleFireAnimNotifies/SpawnProjectile.h"

#include "Camera/FightingGameCamera.h"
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
		
		FVector ForwardDir = FightingCharacter->GetDirectionToEnemy();
		if (FightingCharacter->GetDirectionToEnemy().Dot(FightingCharacter->GetActorForwardVector()) < 0)
		{
			ForwardDir = -FightingCharacter->GetDirectionToEnemy();
		}

		FVector YMovementDir = (FightingCharacter->GetActorRightVector()) * OffsetY;
		if (bYRelativeToCamera)
		{
			YMovementDir = FightingCharacter->CachedCamera->GetActorForwardVector();
			YMovementDir.Z = 0;
			YMovementDir.Normalize();
			YMovementDir *= OffsetY;
		}
			
		FVector DesiredDistance =
			(ForwardDir * OffsetX)  +
			YMovementDir +
			FVector::UpVector * OffsetZ;
		
		FightingCharacter->
			GetActionManager()->
			Server_SpawnProjectile(ProjectileClass, FightingCharacter->GetActorLocation() + DesiredDistance, FightingCharacter->GetActorRotation());
	}
}
