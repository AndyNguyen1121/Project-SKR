// Fill out your copyright notice in the Description page of Project Settings.


#include "AnimNotifies/AttackMovement.h"
#include "Characters/FightingCharacter.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/KismetMathLibrary.h"
#include "Misc/Easing.h"
#include "ProjectSKR/DebugMacros.h"

void UAttackMovement::NotifyBegin(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, float TotalDuration,
                                  const FAnimNotifyEventReference& EventReference)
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
		if (Character->IsLocallyControlled())
		{
			Character->Server_SetAttackMoveDuration(TotalDuration);
			Character->Server_SetAttackMoveElapsedTime(0.f);

			FVector DesiredDistance =
				Character->GetActorForwardVector() * MoveX +
				Character->GetActorRightVector() * MoveY +
				Character->GetActorUpVector() * MoveZ;

			Character->Server_SetAttackMoveStartingLocation(Character->GetActorLocation());
			Character->Server_SetAttackMoveDesiredDistance(DesiredDistance);
			Character->Server_SetAttackMoveDistanceTravelled(FVector::Zero());

			//DEBUG_ERR("Resetting")
		}
	}
	
}

void UAttackMovement::NotifyTick(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, float FrameDeltaTime,
	const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyTick(MeshComp, Animation, FrameDeltaTime, EventReference);

	if (AFightingCharacter* Character = Cast<AFightingCharacter>(MeshComp->GetOwner()))
	{
		if (Character->HasAuthority())
		{
			float Alpha = FEasing::ApplyEasing(Easing, Character->AttackMoveElapsedTime / Character->AttackMoveDuration);
			//float Alpha = FMath::Clamp(Character->AttackMoveElapsedTime / Character->AttackMoveDuration,0.f,1.f);
			FVector MoveDistance = UKismetMathLibrary::VLerp(FVector::Zero(), Character->AttackMoveDesiredDistance, Alpha);
			MoveDistance -= Character->AttackMoveDistanceTravelled;
			Character->AttackMoveDistanceTravelled += MoveDistance;
			Character->AttackMoveElapsedTime += FrameDeltaTime;
			FHitResult Hit;
			Character->GetCharacterMovement()->SafeMoveUpdatedComponent(MoveDistance, Character->GetActorRotation(), true, Hit);
			Character->Client_AddActorOffset(MoveDistance);

			DEBUG_LOG(FString::SanitizeFloat(Alpha))
		}
	}
}

void UAttackMovement::NotifyEnd(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation,
	const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyEnd(MeshComp, Animation, EventReference);
}
