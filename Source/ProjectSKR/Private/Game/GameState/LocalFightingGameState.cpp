// Fill out your copyright notice in the Description page of Project Settings.


#include "Game/GameState/LocalFightingGameState.h"

#include "Camera/FightingGameCamera.h"
#include "Kismet/GameplayStatics.h"
#include "UI/HUD/BattleUI.h"


void ALocalFightingGameState::BeginPlay()
{
	Super::BeginPlay();
	
	Camera = Cast<AFightingGameCamera>(GetWorld()->SpawnActor(CameraBP));
	BattleUI = CreateWidget<UBattleUI>(GetWorld(), PlayerUI);
	BattleUI->AddToViewport();
}

void ALocalFightingGameState::JoinPlayer(APlayerController* Controller)
{
	Super::JoinPlayer(Controller);

	if (Player1 && Player2)
	{
		BattleUI->RegisterPlayer1(Player1);
		BattleUI->RegisterPlayer2(Player2);
	}
}
