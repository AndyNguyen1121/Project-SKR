// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/Menus/RematchWidget.h"
#include "Kismet/GameplayStatics.h"
#include "Components/Button.h"
#include "Game/GameState/FightingGameState.h"
#include "Game/GameInstance/FightingGameInstance.h"
#include "Game/GameState/MenusFightingGameState.h"


void URematchWidget::NativeConstruct()
{
	Super::NativeConstruct();

	RematchButton->OnClicked.AddDynamic(this, &URematchWidget::Rematch);
	CharacterSelectButton->OnClicked.AddDynamic(this, &URematchWidget::CharacterSelect);
	ReturnToMenuButton->OnClicked.AddDynamic(this, &URematchWidget::MainMenu);

	Buttons.Add(RematchButton);
	Buttons.Add(CharacterSelectButton);
	Buttons.Add(ReturnToMenuButton);
	//Buttons[0]->SetFocus();
	Buttons[0]->SetStyle(Focused);
}

void URematchWidget::Rematch()
{
	Cast<AFightingGameState>(UGameplayStatics::GetGameState(GetWorld()))->UpdateGameState(EGameState::PreRound);
	//Cast<UFightingGameInstance>(UGameplayStatics::GetGameInstance(GetWorld()))->SetMenuStatus(EMenuSatus::MainMenu);

	UGameplayStatics::OpenLevelBySoftObjectPtr(GetWorld(), RematchWorld);
}

void URematchWidget::CharacterSelect()
{
	Cast<AFightingGameState>(UGameplayStatics::GetGameState(GetWorld()))->UpdateGameState(EGameState::Menu);
	Cast<UFightingGameInstance>(UGameplayStatics::GetGameInstance(GetWorld()))->SetMenuStatus(EMenuSatus::CharacterSelect);

	UGameplayStatics::OpenLevelBySoftObjectPtr(GetWorld(), CharacterSelectWorld);
}

void URematchWidget::MainMenu()
{
	
	Cast<AFightingGameState>(UGameplayStatics::GetGameState(GetWorld()))->UpdateGameState(EGameState::Menu);
	Cast<UFightingGameInstance>(UGameplayStatics::GetGameInstance(GetWorld()))->SetMenuStatus(EMenuSatus::MainMenu);

	UGameplayStatics::OpenLevelBySoftObjectPtr(GetWorld(), MainMenuWorld);
}

void URematchWidget::MovePlayerInput(int MoveBy, APlayerController* PlayerToMove)
{
	Buttons[CurrentPos]->SetStyle(NotFocused);

	CurrentPos = FMath::WrapExclusive<int>(CurrentPos + MoveBy, 0, Buttons.Num());

	Buttons[CurrentPos]->SetStyle(Focused);
	//Buttons[CurrentPos]->SetUserFocus(PlayerToMove);
}

void URematchWidget::SelectButton()
{
	switch (CurrentPos)
	{
	case 0:
		Rematch();
		break;
	case 1:
		CharacterSelect();
		break;
	case 2:
		MainMenu();
		break;
	default:
		break;
	}
}

void URematchWidget::SetControllerFocus(APlayerController* con)
{
	//RematchButton->SetUserFocus(con);
}
