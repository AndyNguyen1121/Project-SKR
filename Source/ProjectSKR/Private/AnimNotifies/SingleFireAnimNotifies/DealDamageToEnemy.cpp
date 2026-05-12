// Fill out your copyright notice in the Description page of Project Settings.


#include "AnimNotifies/SingleFireAnimNotifies/DealDamageToEnemy.h"

#include "Characters/CharacterCombatManager.h"
#include "Characters/FightingCharacter.h"
#include "Enums/FightingEnums.h"

UDealDamageToEnemy::UDealDamageToEnemy()
{
	HitReaction = EReactionState::ERS_None;
}

void UDealDamageToEnemy::Notify(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation,
                                const FAnimNotifyEventReference& EventReference)
{
	Super::Notify(MeshComp, Animation, EventReference);

	
	if (!IsValid(MeshComp) || !IsValid(MeshComp->GetOwner()))
		return;

	if (AFightingCharacter* FightingCharacter = Cast<AFightingCharacter>(MeshComp->GetOwner()))
	{
		if (!FightingCharacter->IsLocallyControlled())
			return;

		FightingCharacter->GetCombatManager()->Server_DealDamageRawToEnemy(Damage, HitReaction, KnockUpForce, KnockBackForce, StunFrames);
	}
}
