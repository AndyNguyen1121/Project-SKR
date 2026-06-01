// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Object.h"
#include "CharacterAudioManager.generated.h"

/**
 * 
 */
UCLASS()
class PROJECTSKR_API UCharacterAudioManager : public UActorComponent
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere)
	USoundBase* LightAttack;
	UPROPERTY(EditAnywhere)
	USoundBase* HeavyAttack;
	UPROPERTY(EditAnywhere)
	USoundBase* HeavyBlock;
	UPROPERTY(EditAnywhere)
	USoundBase* LightBlock;
	
};
