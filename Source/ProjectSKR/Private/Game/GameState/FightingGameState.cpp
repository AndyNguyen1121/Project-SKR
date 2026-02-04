// Fill out your copyright notice in the Description page of Project Settings.


#include "Game/GameState/FightingGameState.h"

#include "Characters/FightingCharacter.h"
#include "Net/UnrealNetwork.h"
#include "ProjectSKR/DebugMacros.h"

void AFightingGameState::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(AFightingGameState, Player1)
	DOREPLIFETIME(AFightingGameState, Player2)
}

ACharacter* AFightingGameState::GetEnemyPlayer(const APawn* Player)
{
	if (!Cast<AFightingCharacter>(Player))
	{
		DEBUG_ERR("Tried to retrieve enemy but the object calling the function is not a fighting game character.")
		return nullptr;
	}


	
	if (Player == Player1)
	{
		return Cast<ACharacter>(Player2);
	}
	else
	{
		return Cast<ACharacter>(Player1);
	}
}