// Fill out your copyright notice in the Description page of Project Settings.


#include "Cheats/FightingCheatManager.h"

#include "Characters/FightingCharacter.h"
#include "Game/GameState/FightingGameState.h"
#include "Kismet/GameplayStatics.h"
#include "ProjectSKR/DebugMacros.h"

void UFightingCheatManager::InitCheatManager()
{
	Super::InitCheatManager();
	DEBUG_ERR("WHERE ARE THE CHEATS")
}


void UFightingCheatManager::DamagePlayer1(int Damage)
{
	if (!IsValid(GetWorld()))
		return;
	
	if (AFightingGameState* GameState = Cast<AFightingGameState>(UGameplayStatics::GetGameState(GetWorld())))
	{
		if (GameState->GetPlayerOne())
		{
			GameState->GetPlayerOne()->Server_ApplyDamage(Damage);
		}
	}
}

void UFightingCheatManager::DamagePlayer2(int Damage)
{
	if (!IsValid(GetWorld()))
		return;
	
	if (AFightingGameState* GameState = Cast<AFightingGameState>(UGameplayStatics::GetGameState(GetWorld())))
	{
		if (GameState->GetPlayerTwo())
		{
			GameState->GetPlayerTwo()->Server_ApplyDamage(Damage);
		}
	}
}