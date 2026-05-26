// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/CheatManager.h"
#include "FightingCheatManager.generated.h"

/**
 * 
 */
UCLASS()
class PROJECTSKR_API UFightingCheatManager : public UCheatManager
{
	GENERATED_BODY()

	virtual void InitCheatManager() override;

public:
	UFUNCTION(Exec)
	void DamagePlayer1(int Damage);

	UFUNCTION(Exec)
	void DamagePlayer2(int Damage);
};
