// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/Menus/MainMenu.h"
#include "Kismet/GameplayStatics.h"
#include "Components/Button.h"

void UMainMenu::NativeConstruct()
{
	GameState = Cast<AFightingGameState>(UGameplayStatics::GetGameState(GetWorld()));
	GameState->UpdateGameState(EGameState::Menu);

	OnlineButton->OnClicked.AddDynamic(this, &UMainMenu::SelectOnline);
	LocalButton->OnClicked.AddDynamic(this, &UMainMenu::SelectLocal);
	TrainingButton->OnClicked.AddDynamic(this, &UMainMenu::SelectTraining);

	FInputModeGameAndUI mode;

	//mode.SetLockMouseToViewportBehavior(EMouseLockMode::LockAlways);
	mode.SetWidgetToFocus(this->GetAccessibleWidget());
	UGameplayStatics::GetPlayerController(GetWorld(), 0)->SetInputMode(mode);

	Super::NativeConstruct();
}

void UMainMenu::SelectOnline()
{
	GameState->SetGameType(EGameType::Online);
	OnPlayModeSelected.Broadcast(EGameType::Online);
}

void UMainMenu::SelectLocal()
{
	GameState->SetGameType(EGameType::Local);
	OnPlayModeSelected.Broadcast(EGameType::Local);
}

void UMainMenu::SelectTraining()
{
	GameState->SetGameType(EGameType::Training);
	OnPlayModeSelected.Broadcast(EGameType::Training);
}
