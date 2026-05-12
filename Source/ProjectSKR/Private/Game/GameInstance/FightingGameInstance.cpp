// Fill out your copyright notice in the Description page of Project Settings.


#include "Game/GameInstance/FightingGameInstance.h"
#include "Characters/FightingCharacter.h"

void UFightingGameInstance::Server_SetPlayer1Character_Implementation(AFightingCharacter* Pawn)
{
	if (Pawn != nullptr) {
		Player1Character = Pawn->GetClass();
	}
}

void UFightingGameInstance::Server_SetPlayer2Character_Implementation(AFightingCharacter* Pawn)
{
	if (Pawn != nullptr) {
		Player2Character = Pawn->GetClass();
	}
}

void UFightingGameInstance::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	//DOREPLIFETIME(UFightingGameInstance, Player1Character);
	//DOREPLIFETIME(UFightingGameInstance, Player2Character);
}

void UFightingGameInstance::Server_SetPlayerCharacterByIndex_Implementation(int PlayerIndex, TSubclassOf<class AFightingCharacter> PawnClass)
{
	if (PlayerIndex == 0) { Player1Character = PawnClass; }
	else if (PlayerIndex == 1) { Player2Character = PawnClass; }
}

TSubclassOf<AFightingCharacter> UFightingGameInstance::GetPlayer1PawnClass()
{
	return Player1Character;
}

TSubclassOf<AFightingCharacter> UFightingGameInstance::GetPlayer2PawnClass()
{
	return Player2Character;
}

TSubclassOf<class AFightingCharacter> UFightingGameInstance::GetPlayerPawn(int Index)
{
	if (Index == 0) { return Player1Character; }
	if (Index == 1) { return Player2Character; }
	return TSubclassOf<class AFightingCharacter>();
}
