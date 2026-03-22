// Fill out your copyright notice in the Description page of Project Settings.


#include "Game/GameMode/FightingGameMode.h"

#include "Characters/FightingCharacter.h"
#include "Game/GameState/FightingGameState.h"
#include "Kismet/GameplayStatics.h"
#include "Net/UnrealNetwork.h"
#include "ProjectSKR/DebugMacros.h"



void AFightingGameMode::PostLogin(APlayerController* NewPlayer)
{
	Super::PostLogin(NewPlayer);

	APawn* Pawn = NewPlayer->GetPawnOrSpectator();
	if (!Pawn) return;

	AFightingGameState* FS = GetGameState<AFightingGameState>();
	if (!FS) return;

	if (!FS->Player1)
	{
		if (AFightingCharacter* FightingCharacter = Cast<AFightingCharacter>(Pawn))
			FS->Player1 = FightingCharacter;
	}
	else if (!FS->Player2)
	{
		if (AFightingCharacter* FightingCharacter = Cast<AFightingCharacter>(Pawn))
			FS->Player2 = FightingCharacter;
	}

	FS->HandlePlayerJoined();
}


