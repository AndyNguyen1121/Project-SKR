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
	AFightingGameState();

	UFUNCTION()
	AFightingCharacter* GetPlayerOne();

	UFUNCTION()
	AFightingCharacter* GetPlayerTwo();

	AFightingCharacter* GetEnemyPlayer(const APawn* Player);

	FVector GetDirectionToEnemy(const AFightingCharacter* Player);

	UFUNCTION(BlueprintCallable, BlueprintGetter)
	float GetRoundTime() { return ElapsedTime; }

private:
	
	UFUNCTION()
	void OnRep_PlayerJoined();

	UFUNCTION()
	void HandlePlayerJoined();
	
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	void Tick(float DeltaTime) override;


private:

	UPROPERTY(ReplicatedUsing=OnRep_PlayerJoined)
	AFightingCharacter* Player1;

	UPROPERTY(ReplicatedUsing=OnRep_PlayerJoined)
	AFightingCharacter* Player2;

	FVector LastNonZeroDirectionToEnemy;

	UPROPERTY(EditDefaultsOnly)
	float RoundStartTime = 99;

	UPROPERTY(Replicated, BlueprintGetter = GetRoundTime)
	float ElapsedTime = 0;

	UPROPERTY(Replicated)
	bool IsRunning = false;

	
};
