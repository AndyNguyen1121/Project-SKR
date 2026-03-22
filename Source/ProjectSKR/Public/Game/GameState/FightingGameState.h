// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameStateBase.h"
#include "FightingGameState.generated.h"

class AFightingCharacter;

/**
 * 
 */
UCLASS()
class PROJECTSKR_API AFightingGameState : public AGameStateBase
{
	GENERATED_BODY()

public:
	UPROPERTY(ReplicatedUsing=OnRep_PlayerJoined)
	AFightingCharacter* Player1;

	UPROPERTY(ReplicatedUsing=OnRep_PlayerJoined)
	AFightingCharacter* Player2;
	
	UFUNCTION()
	void OnRep_PlayerJoined();

	UFUNCTION()
	void HandlePlayerJoined();


	
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
	
	AFightingCharacter* GetEnemyPlayer(const APawn* Player);
};
