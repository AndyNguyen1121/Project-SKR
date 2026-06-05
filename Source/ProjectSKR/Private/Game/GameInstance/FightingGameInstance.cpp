// Fill out your copyright notice in the Description page of Project Settings.


#include "Game/GameInstance/FightingGameInstance.h"
#include "Characters/FightingCharacter.h"
#include "GameFramework/CheatManager.h"
#include "Sound/SoundBase.h"
#include "Kismet/GameplayStatics.h"
#include "Game/GameState/MenusFightingGameState.h"

//#include "UI/CharacterSelect/CharacterChromaSelect.h"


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

void UFightingGameInstance::Init()
{
	Super::Init();

	MenuStatus = EMenuSatus::StartScreen;
}

void UFightingGameInstance::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	//DOREPLIFETIME(UFightingGameInstance, Player1ControllerID);
	//DOREPLIFETIME(UFightingGameInstance, Player2ControllerID);
}

void UFightingGameInstance::Server_SetPlayerCharacterByIndex_Implementation(int PlayerIndex, TSubclassOf<class AFightingCharacter> PawnClass)
{
	if (PlayerIndex == 0) { Player1Character = PawnClass; }
	if (PlayerIndex == 1) { Player2Character = PawnClass; }

}

void UFightingGameInstance::Server_SetPlayerChromaByIndex_Implementation(int PlayerIndex, FCharacterChromaData ChromaData)
{
	if (PlayerIndex == 0) { Player1ChromaData = ChromaData; }
	if (PlayerIndex == 1) { Player2ChromaData = ChromaData; }
}

void UFightingGameInstance::PlaySoundFromInstance(USoundBase* sound)
{
	UGameplayStatics::SpawnSound2D(GetWorld(), sound);
}

FCharacterChromaData UFightingGameInstance::GetChromaData(int PlayerIndex)
{
	if (PlayerIndex == 0) { return Player1ChromaData; }
	if (PlayerIndex == 1) { return Player2ChromaData; }
	return FCharacterChromaData();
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


void UFightingGameInstance::Server_SetControllerID_Implementation(int PlayerIndex, int ControllerID)
{
	//GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Purple, FString::Printf(TEXT("Player %i Set to Device %i"), PlayerIndex, ControllerID));
	if (PlayerIndex == 0) { Player1ControllerID = ControllerID; }
	if (PlayerIndex == 1) { Player2ControllerID = ControllerID; }
}

void UFightingGameInstance::SetMenuStatus(EMenuSatus newStatus)
{
	MenuStatus = newStatus;
}

int UFightingGameInstance::GetControllerID(int PlayerIndex)
{
	if (PlayerIndex == 0) { return Player1ControllerID; }
	if (PlayerIndex == 1) { return Player2ControllerID; }
	return -1;
}

FPlatformUserId UFightingGameInstance::GetControllerPlatform(int PlayerIndex)
{
	if (PlayerIndex == 0) { return Player1Platform; }
	if (PlayerIndex == 1) { return Player2Platform; }
	//GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Red, FString::Printf(TEXT("NO PLATFORM for index: %i"), PlayerIndex));
	return FPlatformUserId::CreateFromInternalId(-1);
}

void UFightingGameInstance::Server_SetControllerPlatform_Implementation(int PlayerIndex, FPlatformUserId Platform)
{
	if (PlayerIndex == 0) { Player1Platform = Platform; }
	if (PlayerIndex == 1) { Player2Platform = Platform; }
}

