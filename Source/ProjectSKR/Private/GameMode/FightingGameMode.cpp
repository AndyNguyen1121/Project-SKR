// Fill out your copyright notice in the Description page of Project Settings.


#include "GameMode/FightingGameMode.h"

#include "Characters/FightingCharacter.h"
#include "Kismet/GameplayStatics.h"
#include "ProjectSKR/DebugMacros.h"

AActor* AFightingGameMode::GetEnemyPlayer(const AActor* Player)
{
	if (!Cast<AFightingCharacter>(Player))
	{
		DEBUG_ERR("Tried to retrieve enemy but the object calling the function is not a fighting game character.")
		return nullptr;
	}
	
	if (Player == Player1)
	{
		return Player2;
	}
	else
	{
		return Player1;
	}
}

