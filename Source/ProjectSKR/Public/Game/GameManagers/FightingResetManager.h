// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "FightingResetManager.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnRoundReset);
UCLASS()
class PROJECTSKR_API AFightingResetManager : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AFightingResetManager();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:

	FTransform GetPlayerSpawn(int PlayerIndex);

	void SpawnPlayers(class AFightingCharacter*& Player1Character, class AFightingCharacter*& Player2Character);

	UFUNCTION()
	void ResetPositions();

	UPROPERTY()
	FOnRoundReset OnRoundReset;

protected:
	UPROPERTY(EditAnywhere)
	TArray<AActor*> StartPositions;

	TArray<class AFightingCharacter*> Players;

	class UFightingGameInstance* instance;
};
