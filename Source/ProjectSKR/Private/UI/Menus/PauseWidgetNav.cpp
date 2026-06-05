// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/Menus/PauseWidgetNav.h"
#include "UI/Menus/PauseMenu.h"


APauseWidgetNav::APauseWidgetNav()
{
	PrimaryActorTick.bCanEverTick = true;
}

void APauseWidgetNav::AssignBinds(UEnhancedInputComponent* PlayerInput)
{
	Super::AssignBinds(PlayerInput);

	//GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Blue, FString::Printf(TEXT("Assigning Binds")));
	PlayerInput->BindAction(MoveUpAction, ETriggerEvent::Started, this, &APauseWidgetNav::MoveUp);
	PlayerInput->BindAction(MoveDownAction, ETriggerEvent::Started, this, &APauseWidgetNav::MoveDown);
	PlayerInput->BindAction(PauseAction, ETriggerEvent::Started, this, &APauseWidgetNav::Unpause);
}

void APauseWidgetNav::MoveUp(const FInputActionValue& Value) {
	PauseWidget->MovePlayerBy(-1);
}
void APauseWidgetNav::MoveDown(const FInputActionValue& Value) {
	PauseWidget->MovePlayerBy(1);
}

void APauseWidgetNav::Unpause(const FInputActionValue& Value)
{
	UGameplayStatics::PlaySound2D(GetWorld(), BackSound);
	PauseWidget->SelectItem();
}

void APauseWidgetNav::ResumeFromOther()
{
	//PauseWidget->ResumeFromPlayer();
}

void APauseWidgetNav::ConfirmSelect(const FInputActionValue& Value)
{
	Super::ConfirmSelect(Value);
	PauseWidget->SelectItem();
	UGameplayStatics::PlaySound2D(GetWorld(), SelectSound);
}

void APauseWidgetNav::BackSelect(const FInputActionValue& Value)
{
	UGameplayStatics::PlaySound2D(GetWorld(),BackSound);
	PauseWidget->SelectItem();
}
