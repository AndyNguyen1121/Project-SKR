// Fill out your copyright notice in the Description page of Project Settings.


#include "AnimNotifies/AnimNotifies/MoveCharacter.h"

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
		
		if (Character->IsLocallyControlled() && !Character->GetCombatManager()->bStoppedMovement)
		{
			if (Character->bIsOverlapping && bStopOnPushBoxCollision)
			{
				return;
			}
			else
			{
				DEBUG_LOG("Something is wrong here")
			}
			
			FVector DesiredDistance =
				Character->GetActorForwardVector() * MoveX +
				Character->GetActorRightVector() * MoveY +
				Character->GetActorUpVector() * MoveZ;

			Character->GetCombatManager()->ActivateAttackMovement(DesiredDistance);
			Character->GetCombatManager()->bStopAttackMovementOnHit = bStopOnHit;
			Character->GetCombatManager()->bStopMovementOnPushBoxCollision = bStopOnPushBoxCollision;
			
		}
	}
}
