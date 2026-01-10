// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "FightingGameMode.generated.h"

class AFightingGameCamera;
class UCameraComponent;
/**
 * 
 */
UCLASS()
class PROJECTSKR_API AFightingGameMode : public AGameModeBase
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
