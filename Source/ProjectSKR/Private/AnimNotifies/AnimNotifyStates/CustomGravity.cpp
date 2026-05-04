// Fill out your copyright notice in the Description page of Project Settings.


#include "AnimNotifies/AnimNotifyStates/CustomGravity.h"

#include "Characters/FightingCharacter.h"

void UCustomGravity::NotifyBegin(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, float TotalDuration,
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

	if (AFightingCharacter* FightingCharacter = Cast<AFightingCharacter>(MeshComp->GetOwner()))
	{
		if (!FightingCharacter->IsLocallyControlled())
			return;

		FightingCharacter->Server_StartGravityCurve(GravityCurve, TotalDuration, bStopCurrentVelocity);
	}
}

void UCustomGravity::NotifyTick(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, float FrameDeltaTime,
	const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyTick(MeshComp, Animation, FrameDeltaTime, EventReference);
}

void UCustomGravity::NotifyEnd(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation,
	const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyEnd(MeshComp, Animation, EventReference);
	
}
