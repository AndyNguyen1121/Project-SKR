// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/Menus/StartMainPawn.h"
#include "EnhancedInputSubsystems.h"
#include "Game/GameInstance/FightingGameInstance.h"
#include "EnhancedInputComponent.h"
#include "UI/Menus/MainMenu.h"


// Sets default values
AStartMainPawn::AStartMainPawn()
{
 	// Set this pawn to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

// Called when the game starts or when spawned
void AStartMainPawn::BeginPlay()
{
	Super::BeginPlay();
	
	Instance = Cast<UFightingGameInstance>(UGameplayStatics::GetGameInstance(GetWorld()));
}


void AStartMainPawn::AssignBinds(UEnhancedInputComponent* PlayerInput) {
	Super::AssignBinds(PlayerInput);

	//GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Green, FString::Printf(TEXT("Binding")));
	PlayerInput->BindAction(MoveUpAction, ETriggerEvent::Started, this, &AStartMainPawn::MoveUp);
	PlayerInput->BindAction(MoveDownAction, ETriggerEvent::Started, this, &AStartMainPawn::MoveDown);
	PlayerInput->BindAction(PauseAction, ETriggerEvent::Started, this, &AStartMainPawn::BackSelect);
}

void AStartMainPawn::ConfirmSelect(const FInputActionValue& Value)
{
	Super::ConfirmSelect(Value);

	//GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Green, FString::Printf(TEXT("Got Confirm Input")));
	if (!IsValid(mainMenu)) {
		
		Instance->Server_SetControllerPlatform(0, PlatformID);
		OnComplete.ExecuteIfBound(PlatformID, Cast<APlayerController>(GetController()));
	}
	else {
		mainMenu->SelectItem();
	}
}

void AStartMainPawn::BackSelect(const FInputActionValue& Value)
{
	if (!IsValid(mainMenu)) {
		//UKismetSystemLibrary::QuitGame(GetWorld(), GetWorld()->GetFirstPlayerController(), EQuitPreference::Quit, true);
		return;
	}
	Super::BackSelect(Value);
}

void AStartMainPawn::MoveUp(const FInputActionValue& Value) {
	if (IsValid(mainMenu)) {
		//GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Green, FString::Printf(TEXT("Up")));
		mainMenu->MoveSelect(-1);
	}
}
void AStartMainPawn::MoveDown(const FInputActionValue& Value) {
	if (IsValid(mainMenu)) {
		//GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Green, FString::Printf(TEXT("Down")));
		mainMenu->MoveSelect(1);
	}
}




