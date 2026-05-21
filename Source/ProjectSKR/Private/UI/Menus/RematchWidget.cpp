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
	RematchButton->SetFocus();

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

void URematchWidget::MovePlayerInput(int MoveBy, APlayerController* PlayerToMove)
{
	CurrentPos = FMath::WrapExclusive(CurrentPos + MoveBy, 0, 2);


	switch (CurrentPos)
	{
	case 0:
		RematchButton->SetUserFocus(PlayerToMove);
		break;
	case 1:
		CharacterSelectButton->SetUserFocus(PlayerToMove);
		break;
	case 2:
		ReturnToMenuButton->SetUserFocus(PlayerToMove);
		break;
	default:
		break;
	}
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
	RematchButton->SetUserFocus(con);
}
