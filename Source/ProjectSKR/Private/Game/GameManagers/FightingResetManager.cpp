// Fill out your copyright notice in the Description page of Project Settings.


#include "Game/GameManagers/FightingResetManager.h"
#include "Game/GameInstance/FightingGameInstance.h"
#include "Characters/FightingCharacter.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/PlayerStart.h"



// Sets default values
AFightingResetManager::AFightingResetManager()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

// Called when the game starts or when spawned
void AFightingResetManager::BeginPlay()
{
	Super::BeginPlay();
	
	instance = Cast<UFightingGameInstance>(UGameplayStatics::GetGameInstance(GetWorld()));
	OnRoundReset.AddDynamic(this, &AFightingResetManager::ResetPositions);
}


FTransform AFightingResetManager::GetPlayerSpawn(int PlayerIndex)
{
	if (PlayerIndex < StartPositions.Num()) {
		return StartPositions[PlayerIndex]->GetTransform();
	}
	return FTransform();
}

void AFightingResetManager::SpawnPlayers(AFightingCharacter*& Player1Character, AFightingCharacter*& Player2Character)
{
	if (!IsValid(instance)) {
		instance = Cast<UFightingGameInstance>(UGameplayStatics::GetGameInstance(GetWorld()));
	}

	if (StartPositions.IsEmpty() || StartPositions.Num() < 2) {
		UGameplayStatics::GetAllActorsOfClass(this, APlayerStart::StaticClass(), StartPositions);
		//StartPositions.Reserve(StartPositions.Num() - 1);
	}

	AFightingCharacter* p1 = GetWorld()->SpawnActor<AFightingCharacter>(instance->GetPlayerPawn(0), StartPositions[1]->GetTransform());
	p1->SetChromaInfo(instance->GetChromaData(0));
	
	//GEngine->AddOnScreenDebugMessage(-1, 10, FColor::Magenta, FString::Printf(TEXT("P1 Class %s"), *instance->GetPlayerPawn(0).GetDefaultObject()->GetFName().ToString()));


	AFightingCharacter* p2 = GetWorld()->SpawnActor<AFightingCharacter>(instance->GetPlayerPawn(1), StartPositions[0]->GetTransform());
	p2->SetChromaInfo(instance->GetChromaData(1));

	//GEngine->AddOnScreenDebugMessage(-1, 10, FColor::Magenta, FString::Printf(TEXT("P2 Class %s"), *instance->GetPlayerPawn(1).GetDefaultObject()->GetFName().ToString()));

	Players = { p1, p2 };


	Player1Character = p1;
	Player2Character = p2;


}

void AFightingResetManager::ResetPositions()
{
	//GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Cyan, FString::Printf(TEXT("Resetting Positions")));

	Players[0]->SetActorTransform(StartPositions[1]->GetTransform());
	Players[1]->SetActorTransform(StartPositions[0]->GetTransform());
}

