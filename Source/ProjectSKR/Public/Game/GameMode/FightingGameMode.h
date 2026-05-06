// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "FightingGameMode.generated.h"

class AFightingCharacter;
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
	virtual void StartPlay() override;
	virtual void PostLogin(APlayerController* NewPlayer) override;
	virtual AActor* ChoosePlayerStart_Implementation(AController* Player) override;

	UFUNCTION(BlueprintCallable)
	AFightingCharacter* PlayerJoined(APlayerController* Player);
	
	UPROPERTY(BlueprintReadWrite)
	APlayerController* ControllerOne;
	
	UPROPERTY(BlueprintReadWrite)
	APlayerController* ControllerTwo;

	UFUNCTION(BlueprintCallable)
	void SpawnPlayer(APlayerController* Player);

private:
	TArray<AActor*> PlayerStarts;
	int PlayersJoined;
	class UFightingGameInstance* instance;
};
