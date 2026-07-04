// Fill out your copyright notice in the Description page of Project Settings.


#include "Game/GameMode/LocalFightingGameMode.h"
#include "Game/GameInstance/FightingGameInstance.h"
#include "Kismet/GameplayStatics.h"
#include "Game/GameState/FightingGameState.h"


void ALocalFightingGameMode::StartPlay()
{
	Super::StartPlay();
	
	//AFightingGameState* gamestate = Cast<AFightingGameState>(UGameplayStatics::GetGameState(GetWorld()));
	if (instance->SavedGameType != EGameType::Training) {
		if (instance->GetControllerPlatform(0) == -1 && instance->GetControllerPlatform(1) == -1) {
			instance->Server_SetControllerPlatform(0, FPlatformUserId::CreateFromInternalId(0));
			instance->Server_SetControllerPlatform(1, FPlatformUserId::CreateFromInternalId(1));
			GEngine->AddOnScreenDebugMessage(-1, 5, FColor::White, FString::Printf(TEXT("No Vales")));


		}

		
		APlayerController* PlayerOneController = UGameplayStatics::CreatePlayerFromPlatformUser(GetWorld(), instance->GetControllerPlatform(0));
		APlayerController* PlayerTwoController = UGameplayStatics::CreatePlayerFromPlatformUser(GetWorld(), instance->GetControllerPlatform(1));
	}
	//GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Orange, FString::Printf(TEXT("P1 Platform: %i"), instance->GetControllerPlatform(0).GetInternalId()));
	//GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Orange, FString::Printf(TEXT("P2 Platform: %i"), instance->GetControllerPlatform(1).GetInternalId()));
	/*
	if (instance->SavedGameType != EGameType::Training)
		
	else
		APlayerController* PlayerTwoController = UGameplayStatics::CreatePlayerFromPlatformUser(GetWorld(), instance->GetControllerPlatform(4));*/

		//APlayerController* PlayerTwoController = UGameplayStatics::CreatePlayer(GetWorld());
		// APlayerController* PlayerTwoController = UGameplayStatics::CreatePlayerFromPlatformUser(GetWorld(), FPlatformUserId::CreateFromInternalId(-1));


	//GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Orange, FString::Printf(TEXT("Player 1 Platform %i"), instance->GetControllerPlatform(0).GetInternalId()));

	//UFightingGameInstance* instance = Cast<UFightingGameInstance>(UGameplayStatics::GetGameInstance(GetWorld()));
	/*
	if (instance->GetControllerID(0) != -1)
		PlayerOneController->GetLocalPlayer()->SetControllerId(instance->GetControllerID(0));
	else
		instance->Server_SetControllerID(0, PlayerOneController->GetLocalPlayer()->GetControllerId());

	if (instance->GetControllerID(1) != -1)
		PlayerTwoController->GetLocalPlayer()->SetControllerId(instance->GetControllerID(1));
	else
		instance->Server_SetControllerID(2, PlayerTwoController->GetLocalPlayer()->GetControllerId());*/
}
