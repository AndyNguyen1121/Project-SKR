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
#include "Game/GameInstance/FightingGameInstance.h"

void AFightingGameMode::StartPlay()
{
	Super::StartPlay();
	UGameplayStatics::GetAllActorsOfClass(this, APlayerStart::StaticClass(), PlayerStarts);

	instance = Cast<UFightingGameInstance>(UGameplayStatics::GetGameInstance(GetWorld()));

	PlayersJoined = 0;

	//SpawnPlayer(UGameplayStatics::GetPlayerController(GetWorld(),0));
}

void AFightingGameMode::PostLogin(APlayerController* NewPlayer)
{
	Super::PostLogin(NewPlayer);


	//SpawnPlayer(NewPlayer);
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


void AFightingGameMode::SpawnPlayer(APlayerController* Player)
{
	if (!PlayerStarts.IsValidIndex(PlayersJoined)) { 
		GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Red, FString::Printf(TEXT("Not Valid Index")));
		return; }
	FActorSpawnParameters params;
	GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Green, FString::Printf(TEXT("Valid Index at %i"), PlayersJoined));
	//UClass* classRef = instance->GetPlayerPawn(PlayersJoined).Get();
	AFightingCharacter* pawn = GetWorld()->SpawnActor<AFightingCharacter>(instance->GetPlayerPawn(PlayersJoined).Get(), PlayerStarts[PlayersJoined]->GetActorTransform(), params);
	Player->Possess(pawn);
	PlayersJoined++;
}


