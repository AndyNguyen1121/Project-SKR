// Fill out your copyright notice in the Description page of Project Settings.


#include "AnimNotifies/Jump.h"

#include "Characters/CharacterInputManager.h"
#include "Characters/FightingCharacter.h"

void UJump::Notify(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation,
                   const FAnimNotifyEventReference& EventReference)
{
	Super::Notify(MeshComp, Animation, EventReference);

	if (!IsValid(MeshComp))
		return;

	if (AFightingCharacter* FightingCharacter = Cast<AFightingCharacter>(MeshComp->GetOwner()))
	{
		/*if (FightingCharacter->IsLocallyControlled())
			FightingCharacter->Server_HandleJumpInput(FightingCharacter->GetInputManager()->LocalMovementDirection.X);*/
	}
}
