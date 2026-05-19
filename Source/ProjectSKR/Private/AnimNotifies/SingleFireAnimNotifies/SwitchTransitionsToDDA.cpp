// Fill out your copyright notice in the Description page of Project Settings.


#include "../../../Public/AnimNotifies/SingleFireAnimNotifies/SwitchTransitionsToDDA.h"

#include "Characters/FightingCharacter.h"
#include "StateMachine/Character/CharacterStateMachineManager.h"

void USwitchTransitionsToDDA::Notify(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation,
                          const FAnimNotifyEventReference& EventReference)
{
	Super::Notify(MeshComp, Animation, EventReference);

	if (!IsValid(MeshComp) || !IsValid(MeshComp->GetOwner()))
		return;

	if (AFightingCharacter* FightingCharacter = Cast<AFightingCharacter>(MeshComp->GetOwner()))
	{
		if (!FightingCharacter->IsLocallyControlled())
			return;
		
		FightingCharacter->GetStateMachineManager()->SetCurrentTransitionStatesSetToIdle();
	}
}
