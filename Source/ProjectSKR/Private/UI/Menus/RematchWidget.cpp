// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/Menus/RematchWidget.h"
#include "Kismet/GameplayStatics.h"
#include "Components/Button.h"
#include "Game/GameState/FightingGameState.h"

void URematchWidget::NativeConstruct()
{
	Super::NativeConstruct();

	RematchButton->OnClicked.AddDynamic(this, &URematchWidget::Rematch);
	CharacterSelectButton->OnClicked.AddDynamic(this, &URematchWidget::CharacterSelect);
	ReturnToMenuButton->OnClicked.AddDynamic(this, &URematchWidget::MainMenu);
}

void URematchWidget::Rematch()
{
	Cast<AFightingGameState>(UGameplayStatics::GetGameState(GetWorld()))->UpdateGameState(EGameState::PreRound);

	//UGameplayStatics::Open
	UGameplayStatics::OpenLevelBySoftObjectPtr(GetWorld(), RematchWorld);
}

void URematchWidget::CharacterSelect()
{
	Cast<AFightingGameState>(UGameplayStatics::GetGameState(GetWorld()))->UpdateGameState(EGameState::Menu);
	UGameplayStatics::OpenLevelBySoftObjectPtr(GetWorld(), CharacterSelectWorld);
}

void URematchWidget::MainMenu()
{
	Cast<AFightingGameState>(UGameplayStatics::GetGameState(GetWorld()))->UpdateGameState(EGameState::Menu);
	UGameplayStatics::OpenLevelBySoftObjectPtr(GetWorld(), MainMenuWorld);
}
