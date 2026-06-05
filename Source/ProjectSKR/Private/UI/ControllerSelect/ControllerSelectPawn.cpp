// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/ControllerSelect/ControllerSelectPawn.h"
#include "Kismet/GameplayStatics.h"
#include "TimerManager.h"

// Sets default values
AControllerSelectPawn::AControllerSelectPawn()
{
 	// Set this pawn to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

void AControllerSelectPawn::BeginPlay()
{
	Super::BeginPlay();
	if (MenuState) {
		MenuState->AddUIController(this);
	}
}

void AControllerSelectPawn::AssignBinds(UEnhancedInputComponent* PlayerInput)
{
	Super::AssignBinds(PlayerInput);

	PlayerInput->BindAction(MoveRightAction, ETriggerEvent::Started, this, &AControllerSelectPawn::MoveIconRight);
	PlayerInput->BindAction(MoveLeftAction, ETriggerEvent::Started, this, &AControllerSelectPawn::MoveIconLeft);
}

void AControllerSelectPawn::MoveIconRight(const FInputActionValue& Value)
{
	OnMoveValue.ExecuteIfBound(1, ControllerToMove);
}

void AControllerSelectPawn::MoveIconLeft(const FInputActionValue& Value)
{
	OnMoveValue.ExecuteIfBound(-1, ControllerToMove);
}


void AControllerSelectPawn::ConfirmSelect(const FInputActionValue& Value)
{
	Super::ConfirmSelect(Value);
	
	OnConfirm.ExecuteIfBound();
	//FTimerManager::SetTimerForNextTick([this]() {
	if (MenuState) {
		//Destroy();
		MenuState->ChangeMenuState(EMenuSatus::CharacterSelect);
	}
	else
		UGameplayStatics::OpenLevelBySoftObjectPtr(GetWorld(), AfterControllerSelect);
		//});
}

void AControllerSelectPawn::BackSelect(const FInputActionValue& Value)
{
	Super::BackSelect(Value);
	//Destroy();
}

