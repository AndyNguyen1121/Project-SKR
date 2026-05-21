// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/Menus/PauseMenu.h"
#include "Kismet/GameplayStatics.h"
#include "Game/GameState/FightingGameState.h"
#include "Components/Button.h"

void UPauseMenu::NativeConstruct()
{
	FightingGameState = Cast<AFightingGameState>(UGameplayStatics::GetGameState(GetWorld()));

	FightingGameState->OnGameStateChange.AddDynamic(this, &UPauseMenu::OnUpdateGameState);

	Resume->OnClicked.AddDynamic(this, &UPauseMenu::ResumeGame);
	
	Super::NativeConstruct();
}

void UPauseMenu::OnUpdateGameState(EGameState NewGameState)
{
	switch (NewGameState)
	{
	case EGameState::Paused:
		if (true) {
			SetVisibility(ESlateVisibility::Visible);
			APlayerController* con = UGameplayStatics::GetPlayerController(GetWorld(), 0);
			con->bShowMouseCursor = true;
			FInputModeGameAndUI InputMode;
			con->SetInputMode(InputMode);
		}
		break;
	default:
		if (IsVisible()) { 
			SetVisibility(ESlateVisibility::Hidden); 
			APlayerController* con = UGameplayStatics::GetPlayerController(GetWorld(), 0);
			con->bShowMouseCursor = false;
			FInputModeGameOnly InputMode;
			con->SetInputMode(InputMode);
		}
		LastGameState = NewGameState;
		break;
	}
}

void UPauseMenu::ResumeGame()
{
	FightingGameState->UpdateGameState(EGameState::Playing);
}


