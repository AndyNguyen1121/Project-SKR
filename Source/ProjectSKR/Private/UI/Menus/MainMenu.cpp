// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/Menus/MainMenu.h"
#include "Kismet/GameplayStatics.h"
#include "Components/Button.h"
#include "Blueprint/WidgetTree.h"
#include "Components/Widget.h"
#include "UI/Menus/StartMainPawn.h"
#include "GameFramework/Pawn.h"
#include "TimerManager.h"
#include "Sound/SoundBase.h"
#include "Game/GameInstance/FightingGameInstance.h"


void UMainMenu::NativeConstruct()
{
	Super::NativeConstruct();
	GameState = Cast<AFightingGameState>(UGameplayStatics::GetGameState(GetWorld()));
	instance = Cast<UFightingGameInstance>(UGameplayStatics::GetGameInstance(GetWorld()));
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

FTimerHandle handle;
void UMainMenu::SelectOnline()
{
	//GetWorld()->GetTimerManager().SetTimer(handle, [this]() {
		GameState->SetGameType(EGameType::Online);
		OnPlayModeSelected.Broadcast(EGameType::Online);
	//	}, 1, false, .5);
}

void UMainMenu::SelectLocal()
{
	//GetWorld()->GetTimerManager().SetTimerForNextTick([this]() {
	//GetWorld()->GetTimerManager().SetTimer(handle, [this]() {
		GameState->SetGameType(EGameType::Local);
		OnPlayModeSelected.Broadcast(EGameType::Local);
	//	}, 1, false, .5);
}

void UMainMenu::SelectTraining()
{
	
	//GetWorld()->GetTimerManager().SetTimer(handle,[this](){
		GameState->SetGameType(EGameType::Training);
		OnPlayModeSelected.Broadcast(EGameType::Training);
	//	},1,false, .5);
}

void UMainMenu::MoveSelect(int MoveBy)
{
	//GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Yellow, FString::Printf(TEXT("Moved %i"), PlayerPosition));
	Buttons[PlayerPosition]->SetStyle(UnFocusedStyle);
	//Buttons[PlayerPosition]->Appear(Buttons[PlayerPosition]->GetStyle().Normal);

	PlayerPosition = FMath::WrapExclusive<int>(PlayerPosition + MoveBy, 0, Buttons.Num());

	Buttons[PlayerPosition]->SetStyle(FocusedStyle);
	//Buttons[PlayerPosition]->SetUserFocus(PlayerCon);
}

void UMainMenu::SelectItem()
{
	//ClickButtonSound->Start
	//UGameplayStatics::PlaySound2D(GetWorld(), ClickButtonSound);
	instance->PlaySoundFromInstance(ClickButtonSound);
	
	Buttons[PlayerPosition]->OnClicked.Broadcast();
	//Buttons[PlayerPosition]->GetStyle().ClickedSlateSound;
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
