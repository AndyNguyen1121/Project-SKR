// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Object.h"
#include "CharacterAudioManager.generated.h"

class AFightingCharacter;
enum class EHitBoxType : uint8;
/**
 * 
 */
UCLASS()
class PROJECTSKR_API UCharacterAudioManager : public UActorComponent
{
	GENERATED_BODY()

	virtual void BeginPlay() override;

public:
	UFUNCTION(Server, Reliable)
	void Server_PlayHitSFX(EHitBoxType HitBoxType);

	UFUNCTION(NetMulticast, Reliable)
	void Multicast_PlayHitSFX(EHitBoxType HitBoxType);

	UFUNCTION(Server, Reliable)
	void Server_PlayBlockFX(EHitBoxType HitBoxType);

	UFUNCTION(NetMulticast, Reliable)
	void Multicast_PlayBlockSFX(EHitBoxType HitBoxType);

public:
	UPROPERTY(EditAnywhere)
	USoundBase* LightAttack;
	UPROPERTY(EditAnywhere)
	USoundBase* HeavyAttack;
	UPROPERTY(EditAnywhere)
	USoundBase* HeavyBlock;
	UPROPERTY(EditAnywhere)
	USoundBase* LightBlock;

protected:
	UPROPERTY()
	AFightingCharacter* FightingCharacterOwner;
	
};
