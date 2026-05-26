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

	Buttons.Add(RematchButton);
	Buttons.Add(CharacterSelectButton);
	Buttons.Add(ReturnToMenuButton);
	//Buttons[0]->SetFocus();
	Buttons[0]->SetStyle(Focused);

	GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Yellow, FString::Printf(TEXT("Creating")));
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
	Buttons[CurrentPos]->SetStyle(NotFocused);

	CurrentPos = FMath::WrapExclusive<int>(CurrentPos + MoveBy, 0, Buttons.Num());

	GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Cyan, FString::Printf(TEXT("Moving to %i"), CurrentPos));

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
