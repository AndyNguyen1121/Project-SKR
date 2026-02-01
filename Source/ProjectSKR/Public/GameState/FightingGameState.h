// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameStateBase.h"
#include "FightingGameState.generated.h"

/**
 * 
 */
UCLASS()
class PROJECTSKR_API AFightingGameState : public AGameStateBase
{
	GENERATED_BODY()

public:
	UPROPERTY(Replicated)
	APawn* Player1;

	UPROPERTY(Replicated)
	APawn* Player2;

	
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
	ACharacter* GetEnemyPlayer(const APawn* Player);
};
