// Fill out your copyright notice in the Description page of Project Settings.


#include "Game/GameMode/FightingGameMode.h"

#include "OnlineSubsystem.h"
#include "Characters/FightingCharacter.h"
#include "Game/GameState/FightingGameState.h"
#include "GameFramework/PlayerStart.h"
#include "Interfaces/OnlineSessionDelegates.h"
#include "Kismet/GameplayStatics.h"
#include "Net/UnrealNetwork.h"
#include "ProjectSKR/DebugMacros.h"

void AFightingGameMode::StartPlay()
{
	Super::StartPlay();
	UGameplayStatics::GetAllActorsOfClass(this, APlayerStart::StaticClass(), PlayerStarts);
}

void AFightingGameMode::PostLogin(APlayerController* NewPlayer)
{
	Super::PostLogin(NewPlayer);

	PlayerJoined(NewPlayer);
}

AActor* AFightingGameMode::ChoosePlayerStart_Implementation(AController* Player)
{
	if (!PlayerStarts.IsValidIndex(PlayersJoined))
		return Super::ChoosePlayerStart_Implementation(Player);

	return PlayerStarts[PlayersJoined++];

	
}

AFightingCharacter* AFightingGameMode::PlayerJoined(APlayerController* Player)
{
	APawn* Pawn = Player->GetPawnOrSpectator();
	if (!Pawn) return nullptr;

	AFightingGameState* FS = GetGameState<AFightingGameState>();
	if (!FS) return nullptr;

	AFightingCharacter* CurrentFightingCharacter = nullptr;

	if (!FS->Player1)
	{
		if (AFightingCharacter* FightingCharacter = Cast<AFightingCharacter>(Pawn))
		{
			CurrentFightingCharacter = FightingCharacter;
			FS->Player1 = FightingCharacter;
			ControllerOne = Player;
		}
	}
	else if (!FS->Player2)
	{
		if (AFightingCharacter* FightingCharacter = Cast<AFightingCharacter>(Pawn))
		{
			CurrentFightingCharacter = FightingCharacter;
			FS->Player2 = FightingCharacter;
			ControllerTwo = Player;
		}
	}

	FS->HandlePlayerJoined();
	return CurrentFightingCharacter;
}


