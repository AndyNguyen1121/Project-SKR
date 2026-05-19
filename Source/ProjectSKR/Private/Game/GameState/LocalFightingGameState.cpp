// Fill out your copyright notice in the Description page of Project Settings.


#include "Game/GameState/LocalFightingGameState.h"
#include "Characters/FightingCharacter.h"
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

	if (BattleUI == nullptr) {
		BattleUI = CreateWidget<UBattleUI>(GetWorld(), PlayerUI);
		BattleUI->AddToViewport();
	}

	if (IsValid(Player1) && IsValid(Player2))
	{
		BattleUI->RegisterPlayer1(Player1);
		BattleUI->RegisterPlayer2(Player2);
	}
	if (IsValid(Player1)) {
		GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Purple, FString::Printf(TEXT("Player 1 Valid")));
	}
	else {
		GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Magenta, FString::Printf(TEXT("Player 1 NOT Valid")));
	}
	if (IsValid(Player2)) {
		GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Purple, FString::Printf(TEXT("Player 2 Valid")));
	}
	else {
		GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Magenta, FString::Printf(TEXT("Player 2 NOT Valid")));
	}
}
