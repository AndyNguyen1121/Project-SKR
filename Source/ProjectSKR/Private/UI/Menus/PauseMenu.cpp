// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/Menus/PauseMenu.h"
#include "Kismet/GameplayStatics.h"
#include "Game/GameState/FightingGameState.h"
#include "Components/Button.h"
#include "Characters/FightingCharacter.h"
#include "UI/Menus/PauseWidgetNav.h"
#include "Blueprint/WidgetTree.h"
#include "Characters/CharacterInputManager.h"


void UPauseMenu::NativeConstruct()
{
	Super::NativeConstruct();

	FightingGameState = Cast<AFightingGameState>(UGameplayStatics::GetGameState(GetWorld()));

	FightingGameState->OnGameStateChange.AddDynamic(this, &UPauseMenu::OnUpdateGameState);

	Resume->OnClicked.AddDynamic(this, &UPauseMenu::SelectItem);
	
	FActorSpawnParameters params;
	NavWidget = GetWorld()->SpawnActor<APauseWidgetNav>(NavWidgetClass, FTransform(), params);
	NavWidget->PauseWidget = this;

	TArray<UWidget*> AllChildren;
	WidgetTree->GetAllWidgets(AllChildren);

	for (UWidget* child : AllChildren) {
		if (UButton* b = Cast<UButton>(child)) {
			Buttons.Add(b);
		}
	}

	SetVisibility(ESlateVisibility::Hidden);
	
}

void UPauseMenu::OnUpdateGameState(EGameState NewGameState)
{
	switch (NewGameState)
	{
	case EGameState::Paused:
		
		break;
	default:
		if (IsVisible()) { 
			SetVisibility(ESlateVisibility::Hidden); 
		}
		LastGameState = NewGameState;
		break;
	}
}

void UPauseMenu::ResumeGame()
{
	PlayerCon->bShowMouseCursor = false;
	FInputModeGameOnly InputMode;
	PlayerCon->SetInputMode(InputMode);
	//PlayerCon->UnPossess();
	PlayerCon->Possess(OldPawn);
	Buttons[PlayerPosition]->SetStyle(NotFocused);
	FightingGameState->UpdateGameState(LastGameState);
	//SetVisibility(ESlateVisibility::Hidden);
}

void UPauseMenu::OnPlayerPause()
{
	SetVisibility(ESlateVisibility::Visible);
	FightingGameState->UpdateGameState(EGameState::Paused);
	//return;
	
	OldPawn = PlayerCon->GetPawn();
	PlayerCon->Possess(NavWidget);
	PlayerCon->bShowMouseCursor = true;

	FInputModeGameAndUI InputMode;
	InputMode.SetWidgetToFocus(this->GetAccessibleWidget());
	PlayerCon->SetInputMode(InputMode);
	PlayerPosition = 0;
	//Buttons[PlayerPosition]->SetUserFocus(PlayerCon);
	Buttons[PlayerPosition]->SetStyle(Focused);
	
}

void UPauseMenu::MovePlayerBy(int MoveBy)
{
	Buttons[PlayerPosition]->SetStyle(NotFocused);

	PlayerPosition = FMath::WrapExclusive<int>(PlayerPosition + MoveBy, 0, Buttons.Num());

	Buttons[PlayerPosition]->SetStyle(Focused);
}

void UPauseMenu::SelectItem() {

	if (Buttons[PlayerPosition] == Resume) {
		ResumeGame();
		return;
	}
	Buttons[PlayerPosition]->OnClicked.Broadcast();
}
