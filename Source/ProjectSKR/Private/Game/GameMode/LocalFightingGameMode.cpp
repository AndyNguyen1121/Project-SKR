// Fill out your copyright notice in the Description page of Project Settings.


#include "Game/GameMode/LocalFightingGameMode.h"

#include "Kismet/GameplayStatics.h"

void ALocalFightingGameMode::StartPlay()
{
	Super::StartPlay();
	
	APlayerController* PlayerOneController = UGameplayStatics::CreatePlayer(GetWorld(), 0);
	APlayerController* PlayerTwoController = UGameplayStatics::CreatePlayer(GetWorld(), 1);
}
