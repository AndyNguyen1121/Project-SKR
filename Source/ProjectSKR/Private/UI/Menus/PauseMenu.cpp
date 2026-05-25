// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/Menus/PauseMenu.h"
#include "Kismet/GameplayStatics.h"
#include "Game/GameState/FightingGameState.h"
#include "Components/Button.h"
#include "Characters/FightingCharacter.h"
#include "UI/Menus/PauseWidgetNav.h"
#include "Blueprint/WidgetTree.h"


void UPauseMenu::NativeConstruct()
{
	Super::NativeConstruct();

	FightingGameState = Cast<AFightingGameState>(UGameplayStatics::GetGameState(GetWorld()));

	FightingGameState->OnGameStateChange.AddDynamic(this, &UPauseMenu::OnUpdateGameState);

	Resume->OnClicked.AddDynamic(this, &UPauseMenu::SelectItem);
	
	FActorSpawnParameters params;
	NavWidget = GetWorld()->SpawnActor<APauseWidgetNav>(NavWidgetClass, FTransform(), params);
	NavWidget->PauseWidget = this;

	/*for (size_t i = 0; i < UGameplayStatics::GetNumPlayerControllers(GetWorld()); i++) {
		if (AFightingCharacter* player = Cast<AFightingCharacter>(UGameplayStatics::GetPlayerCharacter(GetWorld(), i))) {
			//player->OnPauseSelected.BindUObject(this, &UPauseMenu::OnPlayerPause);
		}
	}*/

	TArray<UWidget*> AllChildren;
	WidgetTree->GetAllWidgets(AllChildren);

	for (UWidget* child : AllChildren) {
		if (UButton* b = Cast<UButton>(child)) {
			Buttons.Add(b);
			GEngine->AddOnScreenDebugMessage(-1, 2, FColor::Emerald, FString::Printf(TEXT("Adding Child")));
		}
	}

	SetVisibility(ESlateVisibility::Hidden);
	
}

void UPauseMenu::OnUpdateGameState(EGameState NewGameState)
{
	switch (NewGameState)
	{
	case EGameState::Paused:
		if (true) {
			
			OnPlayerPause();
		}
		break;
	default:
		if (IsVisible()) { 
			SetVisibility(ESlateVisibility::Hidden); 
			//APlayerController* con = UGameplayStatics::GetPlayerController(GetWorld(), 0);
			//con->bShowMouseCursor = false;
			//FInputModeGameOnly InputMode;
			//con->SetInputMode(InputMode);
		}
		LastGameState = NewGameState;
		break;
	}
}

void UPauseMenu::ResumeGame()
{
	if (PlayerCon == nullptr || !IsVisible()) { return; }
	//GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Green, FString::Printf(TEXT("Resuming")));
	//FightingGameState->UpdateGameState(LastGameState);
	/*FightingGameState->UpdateGameState(EGameState::Playing);
	//PlayerCon->bShowMouseCursor = false;
	//FInputModeGameOnly InputMode;
	//PlayerCon->SetInputMode(InputMode);
	//PlayerCon->UnPossess();
	//PlayerCon->Possess(OldPawn);
	//OldPawn = nullptr;
	SetVisibility(ESlateVisibility::Hidden);
	Buttons[PlayerPosition]->SetStyle(NotFocused);*/
	
}

void UPauseMenu::OnPlayerPause()
{
	SetVisibility(ESlateVisibility::Visible);
	return;
	/*
	OldPawn = PlayerCon->GetPawn();
	PlayerCon->UnPossess();		
	PlayerCon->Possess(NavWidget);
	PlayerCon->bShowMouseCursor = true;
	FInputModeGameAndUI InputMode;
	InputMode.SetWidgetToFocus(this->GetAccessibleWidget());
	PlayerCon->SetInputMode(InputMode);
	PlayerPosition = 0;
	Buttons[PlayerPosition]->SetUserFocus(PlayerCon);
	Buttons[PlayerPosition]->SetStyle(Focused);*/
	
}

void UPauseMenu::MovePlayerBy(int MoveBy)
{
	GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Green, FString::Printf(TEXT("Moving by %i"), MoveBy));
	Buttons[PlayerPosition]->SetStyle(NotFocused);
	

	PlayerPosition = FMath::WrapExclusive<int>(PlayerPosition + MoveBy, 0, Buttons.Num());

	Buttons[PlayerPosition]->SetStyle(Focused);
	//Buttons[PlayerPosition]->SetUserFocus(PlayerCon);
	//Buttons[PlayerPosition]->SetFocus();
	

	if (Buttons[PlayerPosition]->GetIsFocusable()) {
		GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Yellow, FString::Printf(TEXT("Focused %i"), PlayerPosition));
	}
	else {
		GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Red, FString::Printf(TEXT("Not Focused %i"), PlayerPosition));
	}
}

void UPauseMenu::SelectItem() {
	ResumeGame();
}
