// Fill out your copyright notice in the Description page of Project Settings.


#include "AnimNotifies/SingleFireAnimNotifies/ChangeBoxSetIndex.h"

#include "Characters/CharacterBoxManager.h"
#include "Characters/FightingCharacter.h"

void UChangeBoxSetIndex::Notify(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation,
	const FAnimNotifyEventReference& EventReference)
{
	Super::Notify(MeshComp, Animation, EventReference);

	if (!IsValid(MeshComp) || !IsValid(MeshComp->GetOwner()))
		return;

	if (AFightingCharacter* FightingCharacter = Cast<AFightingCharacter>(MeshComp->GetOwner()))
	{
		if (!FightingCharacter->IsLocallyControlled())
			return;
		
		UCharacterBoxManager* BoxManager = FightingCharacter->GetBoxManager();

		if (BoxManager)
		{
			BoxManager->ChangeCurrentBoxSetIndex(BoxSetIndex);
		}
	}
	
}
