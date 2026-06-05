// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/CharacterSelect/CharacterSelectConfirm.h"
#include "Kismet/GameplayStatics.h"

void UCharacterSelectConfirm::NativeConstruct()
{
	Super::NativeConstruct();
}

void UCharacterSelectConfirm::DoneWithCharacterSelect()
{
	//GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Emerald, FString::Printf(TEXT("Done with select")));
	UGameplayStatics::OpenLevelBySoftObjectPtr(GetWorld(), LevelToOpen);
}
