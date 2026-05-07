// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "FightingGameState.h"
#include "LocalFightingGameState.generated.h"

class UBattleUI;
class AFightingGameCamera;
/**
 * 
 */
UCLASS()
class PROJECTSKR_API ALocalFightingGameState : public AFightingGameState
{
	GENERATED_BODY()

	virtual void BeginPlay() override;
	virtual void JoinPlayer(APlayerController* Controller) override;

public:
	UPROPERTY(EditAnywhere)
	TSubclassOf<AFightingGameCamera> CameraBP;

	UPROPERTY()
	AFightingGameCamera* Camera;

	UPROPERTY(EditAnywhere)
	TSubclassOf<UBattleUI> PlayerUI;

	UPROPERTY()
	UBattleUI* BattleUI;
};
