// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/Menus/MainMenu.h"
#include "Kismet/GameplayStatics.h"
#include "Components/Button.h"
#include "Blueprint/WidgetTree.h"
#include "Components/Widget.h"
#include "UI/Menus/StartMainPawn.h"
#include "GameFramework/Pawn.h"

void UMainMenu::NativeConstruct()
{
	Super::NativeConstruct();
	GameState = Cast<AFightingGameState>(UGameplayStatics::GetGameState(GetWorld()));
	GameState->UpdateGameState(EGameState::Menu);

	OnlineButton->OnClicked.AddDynamic(this, &UMainMenu::SelectOnline);
	LocalButton->OnClicked.AddDynamic(this, &UMainMenu::SelectLocal);
	TrainingButton->OnClicked.AddDynamic(this, &UMainMenu::SelectTraining);

	FInputModeGameAndUI mode;

	//mode.SetLockMouseToViewportBehavior(EMouseLockMode::LockAlways);
	mode.SetWidgetToFocus(this->GetAccessibleWidget());
	UGameplayStatics::GetPlayerController(GetWorld(), 0)->SetInputMode(mode);


	TArray<UWidget*> AllChildren;
	WidgetTree->GetAllWidgets(AllChildren);

	for (UWidget* child : AllChildren) {
		if (UButton* b = Cast<UButton>(child)) {
			Buttons.Add(b);
		}
	}

	if (AStartMainPawn* pawn = Cast<AStartMainPawn>(UGameplayStatics::GetPlayerController(GetWorld(), 0)->GetPawn())) {
		pawn->mainMenu = this;
		Buttons[0]->SetStyle(FocusedStyle);
		Buttons[0]->SetFocus();
	}
	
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

void UMainMenu::MoveSelect(int MoveBy)
{
	Buttons[PlayerPosition]->SetStyle(UnFocusedStyle);

	PlayerPosition = FMath::WrapExclusive<int>(PlayerPosition + MoveBy, 0, Buttons.Num());

	Buttons[PlayerPosition]->SetStyle(FocusedStyle);
	Buttons[PlayerPosition]->SetFocus();
}

void UMainMenu::SelectItem()
{
	Buttons[PlayerPosition]->OnClicked.Broadcast();
}

void UMainMenu::SetPlayer(APawn* PlayerPawn)
{
}
