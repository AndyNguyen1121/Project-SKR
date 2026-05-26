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

// Called when the game starts or when spawned
/*void AControllerSelectPawn::BeginPlay()
{
	Super::BeginPlay();
	
}

void AControllerSelectPawn::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);

	//GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Green, FString::Printf(TEXT("Binding")));

	APlayerController* PlayerController = Cast<APlayerController>(GetController());

	if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PlayerController->GetLocalPlayer())) {
		//GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Green, FString::Printf(TEXT("Sub")));
		Subsystem->ClearAllMappings();
		Subsystem->AddMappingContext(InputMapping, 0);
	}
}

// Called every frame
void AControllerSelectPawn::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void AControllerSelectPawn::MoveIconBy(int MoveBy)
{
	OnMoveValue.ExecuteIfBound(MoveBy, ControllerToMove);
}*/

void AControllerSelectPawn::ConfirmSelect(const FInputActionValue& Value)
{
	Super::ConfirmSelect(Value);
	
	OnConfirm.ExecuteIfBound();
	//FTimerManager::SetTimerForNextTick([this]() {
		UGameplayStatics::OpenLevelBySoftObjectPtr(GetWorld(), AfterControllerSelect);
		//});
}

void AControllerSelectPawn::BackSelect(const FInputActionValue& Value)
{
	Super::BackSelect(Value);
}

