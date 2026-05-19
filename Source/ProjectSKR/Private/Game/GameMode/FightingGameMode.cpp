// Fill out your copyright notice in the Description page of Project Settings.


#include "Game/GameMode/FightingGameMode.h"
#include "PlayerController/FightingPlayerController.h"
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
	

	instance = Cast<UFightingGameInstance>(UGameplayStatics::GetGameInstance(GetWorld()));
}

void AFightingGameMode::PostLogin(APlayerController* NewPlayer)
{
	Super::PostLogin(NewPlayer);

	if (instance == nullptr) {
		instance = Cast<UFightingGameInstance>(UGameplayStatics::GetGameInstance(GetWorld()));
	}
	if (PlayerStarts.IsEmpty()) {
		UGameplayStatics::GetAllActorsOfClass(this, APlayerStart::StaticClass(), PlayerStarts);
		//SpawnPlayer(Player);
		//return;
	}
	
	SpawnPlayer(NewPlayer);

}

AActor* AFightingGameMode::ChoosePlayerStart_Implementation(AController* Player)
{
	if (!PlayerStarts.IsValidIndex(PlayersJoined))
		return Super::ChoosePlayerStart_Implementation(Player);

	return PlayerStarts[PlayersJoined];

	
}

void AFightingGameMode::SpawnPlayer(APlayerController* Player)
{
	/*if (PlayerStarts.IsEmpty()) {
		UGameplayStatics::GetAllActorsOfClass(this, APlayerStart::StaticClass(), PlayerStarts);
		//SpawnPlayer(Player);
		//return;
	}*/

	if (!PlayerStarts.IsValidIndex(PlayersJoined)) {
		GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Red, FString::Printf(TEXT("Not Valid Index of join")));
		return; 
	}


	if(instance->GetControllerID(PlayersJoined) == -1 && Player->GetLocalPlayer())
		Player->GetLocalPlayer()->SetPlatformUserId(instance->GetControllerPlatform(PlayersJoined));
		//Player->GetLocalPlayer()->SetPlatformUserId(instance->GetControllerPlatform(PlayersJoined));
		//instance->Server_SetControllerID(PlayersJoined, Player->GetLocalPlayer()->GetControllerId());

	//Player->GetLocalPlayer()->SetPlatformUserId(instance->GetControllerPlatform(PlayersJoined));


	FActorSpawnParameters params;
	
	AFightingCharacter* pawn = GetWorld()->SpawnActor<AFightingCharacter>(instance->GetPlayerPawn(PlayersJoined).Get(), PlayerStarts[PlayersJoined]->GetActorTransform(), params);
	Player->UnPossess();
	Player->Possess(pawn);

	PlayersJoined++;

	

	AFightingGameState* FS = GetGameState<AFightingGameState>();
	if (!FS) return;

	FS->JoinPlayer(Player); 
}


