// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "FightingGameMode.h"
#include "LocalFightingGameMode.generated.h"

/**
 * 
 */
UCLASS()
class PROJECTSKR_API ALocalFightingGameMode : public AFightingGameMode
{
	GENERATED_BODY()

	virtual void StartPlay() override;

public:
	TSubclassOf<AFightingGameCamera> CameraClass;

	AFightingGameCamera* CachedCamera;
};
