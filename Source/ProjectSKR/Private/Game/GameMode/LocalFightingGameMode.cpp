// Fill out your copyright notice in the Description page of Project Settings.


#include "Game/GameMode/LocalFightingGameMode.h"
#include "Game/GameInstance/FightingGameInstance.h"
#include "Kismet/GameplayStatics.h"

void ALocalFightingGameMode::StartPlay()
{
	Super::StartPlay();
	
	APlayerController* PlayerOneController = UGameplayStatics::CreatePlayer(GetWorld(), 0);
	APlayerController* PlayerTwoController = UGameplayStatics::CreatePlayer(GetWorld(), 1);

	//UFightingGameInstance* instance = Cast<UFightingGameInstance>(UGameplayStatics::GetGameInstance(GetWorld()));

	if (instance->GetControllerID(0) != -1)
		PlayerOneController->GetLocalPlayer()->SetControllerId(instance->GetControllerID(0));
	else
		instance->Server_SetControllerID(0, PlayerOneController->GetLocalPlayer()->GetControllerId());

	if (instance->GetControllerID(1) != -1)
		PlayerTwoController->GetLocalPlayer()->SetControllerId(instance->GetControllerID(1));
	else
		instance->Server_SetControllerID(2, PlayerTwoController->GetLocalPlayer()->GetControllerId());
}
