// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/GameInstance.h"
#include "FightingGameInstance.generated.h"

/**
 * 
 */
UCLASS()
class PROJECTSKR_API UFightingGameInstance : public UGameInstance
{
	GENERATED_BODY()

public:
	
	UPROPERTY(BlueprintReadWrite)
	AActor* Player1;

	UPROPERTY(BlueprintReadWrite)
	AActor* Player2;

	UFUNCTION(BlueprintCallable)
	AActor* GetEnemyPlayer(const AActor* Player);
};
