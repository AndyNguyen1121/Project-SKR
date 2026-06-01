// Fill out your copyright notice in the Description page of Project Settings.


#include "Characters/CharacterAudioManager.h"

#include "Characters/FightingCharacter.h"
#include "DataAssets/FightingCharacterDataAsset.h"
#include "Kismet/GameplayStatics.h"
#include "ProjectSKR/DebugMacros.h"

void UCharacterAudioManager::Server_PlayHitSFX_Implementation(EHitBoxType HitBoxType)
{
	Multicast_PlayHitSFX(HitBoxType);
}

void UCharacterAudioManager::Multicast_PlayHitSFX_Implementation(EHitBoxType HitBoxType)
{
	if (!IsValid(FightingCharacterOwner))
		return;
	
	USoundBase* SoundToPlay = nullptr;
	switch (HitBoxType)
	{
	case EHitBoxType::EHBT_High:
		SoundToPlay = HeavyAttack;
		break;

	case EHitBoxType::EHBT_Low:
		SoundToPlay = LightAttack;
		break;

	default:
		SoundToPlay = HeavyAttack;
		break;
	}

	if (SoundToPlay)
		UGameplayStatics::PlaySoundAtLocation(GetWorld(), SoundToPlay, FightingCharacterOwner->GetActorLocation(), FightingCharacterOwner->GetActorRotation());
}

void UCharacterAudioManager::BeginPlay()
{
	Super::BeginPlay();

	if (AFightingCharacter* Character = Cast<AFightingCharacter>(GetOwner()))
	{
		FightingCharacterOwner = Character;
	}
	else
	{
		DEBUG_ERR("No fighting character found for AudioManager.")
	}
}

void UCharacterAudioManager::Multicast_PlayBlockSFX_Implementation(EHitBoxType HitBoxType)
{
	if (!IsValid(FightingCharacterOwner))
		return;
	
	USoundBase* SoundToPlay = nullptr;
	switch (HitBoxType)
	{
	case EHitBoxType::EHBT_High:
		SoundToPlay = HeavyBlock;
		break;
	case EHitBoxType::EHBT_Low:
		SoundToPlay = LightBlock;
		break;
	default:
		SoundToPlay = HeavyBlock;
		break;
	};

	if (SoundToPlay)
		UGameplayStatics::PlaySoundAtLocation(GetWorld(), SoundToPlay, FightingCharacterOwner->GetActorLocation(), FightingCharacterOwner->GetActorRotation());
}

void UCharacterAudioManager::Server_PlayBlockFX_Implementation(EHitBoxType HitBoxType)
{
	Multicast_PlayBlockSFX(HitBoxType);
}
