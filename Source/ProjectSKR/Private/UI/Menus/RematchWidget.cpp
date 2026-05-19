// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/Menus/RematchWidget.h"
#include "Kismet/GameplayStatics.h"
#include "Components/Button.h"

void URematchWidget::NativeConstruct()
{
	Super::NativeConstruct();

	RematchButton->OnClicked.AddDynamic(this, &URematchWidget::Rematch);
	CharacterSelectButton->OnClicked.AddDynamic(this, &URematchWidget::CharacterSelect);
	ReturnToMenuButton->OnClicked.AddDynamic(this, &URematchWidget::MainMenu);
}

void URematchWidget::Rematch()
{
	UGameplayStatics::OpenLevelBySoftObjectPtr(GetWorld(), RematchWorld);
}

void URematchWidget::CharacterSelect()
{
	UGameplayStatics::OpenLevelBySoftObjectPtr(GetWorld(), CharacterSelectWorld);
}

void URematchWidget::MainMenu()
{
	UGameplayStatics::OpenLevelBySoftObjectPtr(GetWorld(), MainMenuWorld);
}
