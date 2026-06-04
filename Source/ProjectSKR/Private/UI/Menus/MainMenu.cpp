// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/Menus/MainMenu.h"
#include "Kismet/GameplayStatics.h"
#include "Components/Button.h"
#include "Blueprint/WidgetTree.h"
#include "Components/Widget.h"
#include "UI/Menus/StartMainPawn.h"
#include "GameFramework/Pawn.h"
#include "MetasoundSource.h"
#include "Sound/SoundBase.h"

void UMainMenu::NativeConstruct()
{
	Super::NativeConstruct();
	GameState = Cast<AFightingGameState>(UGameplayStatics::GetGameState(GetWorld()));
	//if (GameState->GetCurrentGameState() != EGameState::Playing) {
		GameState->UpdateGameState(EGameState::Menu);
		LocalButton->OnClicked.AddDynamic(this, &UMainMenu::SelectLocal);
		OnlineButton->OnClicked.AddDynamic(this, &UMainMenu::SelectOnline);
		TrainingButton->OnClicked.AddDynamic(this, &UMainMenu::SelectTraining);
	//}
	//else {
		//RemoveFromParent();
	//}

	//OnlineButton->OnClicked.AddDynamic(this, &UMainMenu::SelectOnline);
	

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
	//GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Yellow, FString::Printf(TEXT("Moved %i"), PlayerPosition));
	Buttons[PlayerPosition]->SetStyle(UnFocusedStyle);

	PlayerPosition = FMath::WrapExclusive<int>(PlayerPosition + MoveBy, 0, Buttons.Num());

	Buttons[PlayerPosition]->SetStyle(FocusedStyle);
	//Buttons[PlayerPosition]->SetUserFocus(PlayerCon);
}

void UMainMenu::SelectItem()
{
	ClickButtonSound->AddPlayingSource();
	//ClickButtonSound->Start
	UGameplayStatics::PlaySound2D(GetWorld(), ClickButtonSound, 1, 1);
	Buttons[PlayerPosition]->OnClicked.Broadcast();
	//Buttons[PlayerPosition]->OnClick
}


void UMainMenu::SetPlayerCon(APlayerController* playerCon)
{
	PlayerCon = playerCon;
	FInputModeGameAndUI mode;

	mode.SetLockMouseToViewportBehavior(EMouseLockMode::LockAlways);
	mode.SetWidgetToFocus(GetAccessibleWidget());
	mode.SetHideCursorDuringCapture(true);
	PlayerCon->SetInputMode(mode);

	TArray<UWidget*> AllChildren;
	WidgetTree->GetAllWidgets(AllChildren);

	//GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Purple, FString::Printf(TEXT("Menu Platform %i"), playerCon->GetLocalPlayer()->GetPlatformUserId().GetInternalId()));

	for (UWidget* child : AllChildren) {
		if (UButton* b = Cast<UButton>(child)) {
			if(b->GetIsEnabled())
				Buttons.Add(b);
		}
	}

	if(AStartMainPawn * pawn = Cast<AStartMainPawn>(playerCon->GetPawn())) {
		pawn->mainMenu = this;
		Buttons[0]->SetStyle(FocusedStyle);
		//Buttons[0]->SetUserFocus(PlayerCon);
	}
}
