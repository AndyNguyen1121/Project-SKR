// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/Menus/RematchPawn.h"
#include "UI/Menus/RematchWidget.h"

// Sets default values
ARematchPawn::ARematchPawn()
{
 	// Set this pawn to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

void ARematchPawn::AssignBinds(UEnhancedInputComponent* PlayerInput)
{
	Super::AssignBinds(PlayerInput);
	
	PlayerInput->BindAction(MoveUpAction, ETriggerEvent::Started, this, &ARematchPawn::MoveUp);
	PlayerInput->BindAction(MoveDownAction, ETriggerEvent::Started, this, &ARematchPawn::MoveDown);
	//PlayerInput->RemoveActionBinding(BackAction, EInputEvent::IE_Pressed);
}

void ARematchPawn::ConfirmSelect(const FInputActionValue& Value)
{
	UGameplayStatics::PlaySound2D(GetWorld(), SelectSound);
	Rematch->SelectButton();
}

void ARematchPawn::BackSelect(const FInputActionValue& Value)
{
}

void ARematchPawn::MoveUp(const FInputActionValue& Value)
{
	Rematch->MovePlayerInput(-1, Cast<APlayerController>(this->GetController()));
}

void ARematchPawn::MoveDown(const FInputActionValue& Value)
{

	Rematch->MovePlayerInput(1, Cast<APlayerController>(this->GetController()));
}


