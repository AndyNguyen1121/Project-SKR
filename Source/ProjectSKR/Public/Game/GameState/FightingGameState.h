// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameStateBase.h"
#include "FightingGameState.generated.h"

class AFightingCharacter;
class AFightingGameMode;

/**
 * 
 */
UCLASS()
class PROJECTSKR_API AFightingGameState : public AGameStateBase
{
	GENERATED_BODY()
	friend class AFightingGameMode;

public:
	UFUNCTION()
	AFightingCharacter* GetPlayerOne();

	UFUNCTION()
	AFightingCharacter* GetPlayerTwo();

	AFightingCharacter* GetEnemyPlayer(const APawn* Player);

	FVector GetDirectionToEnemy(const AFightingCharacter* Player);

private:
	
	UFUNCTION()
	void OnRep_PlayerJoined();

	UFUNCTION()
	void HandlePlayerJoined();
	
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

private:

	UPROPERTY(ReplicatedUsing=OnRep_PlayerJoined)
	AFightingCharacter* Player1;

	UPROPERTY(ReplicatedUsing=OnRep_PlayerJoined)
	AFightingCharacter* Player2;

	FVector LastNonZeroDirectionToEnemy;

	UPROPERTY(EditDefaultsOnly)
	float RoundTime = 99;
};
