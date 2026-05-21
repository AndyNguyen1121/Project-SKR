// Fill out your copyright notice in the Description page of Project Settings.


#include "AnimNotifies/SingleFireAnimNotifies/MoveCharacter.h"

#include "Camera/FightingGameCamera.h"
#include "Characters/CharacterCombatManager.h"
#include "Characters/FightingCharacter.h"
#include "ProjectSKR/DebugMacros.h"

void UMoveCharacter::Notify(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation,
                            const FAnimNotifyEventReference& EventReference)
{
	Super::Notify(MeshComp, Animation, EventReference);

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
		Character->GetCombatManager()->Server_SetAttackMoveIsActive(true);
		Character->GetCombatManager()->bStopAttackMoveOnHit = bStopOnHit;
		
		if (Character->IsLocallyControlled() &&
			!(bStopOnHit && Character->GetCombatManager()->bHitOpponent)
			&& !(Character->GetCombatManager()->bAttackMoveCancelled && bStopOnCollision)
			&& !(Character->bIsOverlapping && bStopOnCollision))
		{
			Character->GetCombatManager()->Server_SetAttackMoveCancelled(false);
			/*
			// FORCE COLLISION CHECK
			if (Character->GetCombatManager()->ResolveAttackMovementCollision() && bStopOnCollision)
			{
				return;
			}
			*/

			FVector ForwardDir = Character->GetDirectionToEnemy();
			if (Character->GetDirectionToEnemy().Dot(Character->GetActorForwardVector()) < 0)
			{
				ForwardDir = -Character->GetDirectionToEnemy();
			}

			FVector YMovementDir = (Character->GetActorRightVector()) * MoveY;
			if (bYRelativeToCamera)
			{
				YMovementDir = Character->CachedCamera->GetActorForwardVector();
				YMovementDir.Z = 0;
				YMovementDir.Normalize();
				YMovementDir *= MoveY;
			}
			
			FVector DesiredDistance =
				(ForwardDir * MoveX)  +
				YMovementDir +
				FVector::UpVector * MoveZ;

			//Character->GetCombatManager()->Server_SetCurrentAttackMoveVelocity(DesiredDistance);
			//Character->Server_ForceCheckCollision();

			/*// FORCE COLLISION CHECK
			if (Character->GetCombatManager()->ResolveAttackMovementCollision() && bStopOnCollision)
			{
				return;
			}*/
			
			Character->GetCombatManager()->ActivateAttackMovement(DesiredDistance, bOverrideVelocity);
			DEBUG_LOG("launched")
		}
	}
}
