// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/Menus/StartMainPawn.h"
#include "EnhancedInputSubsystems.h"
#include "Game/GameInstance/FightingGameInstance.h"
#include "Kismet/GameplayStatics.h"
#include "EnhancedInputComponent.h"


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

// Called every frame
void AStartMainPawn::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void AStartMainPawn::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);

	//GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Green, FString::Printf(TEXT("Binding")));

	APlayerController* PlayerController = Cast<APlayerController>(GetController());

	if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PlayerController->GetLocalPlayer())) {
		//GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Green, FString::Printf(TEXT("Sub")));
		Subsystem->ClearAllMappings();
		Subsystem->AddMappingContext(InputMapping, 0);
		
	}

	if (UEnhancedInputComponent* inputComp = Cast<UEnhancedInputComponent>(InputComponent)) {
		SetupInputs(inputComp);
	}
}

void AStartMainPawn::SetupInputs(UEnhancedInputComponent* PlayerInput) {
	PlayerInput->BindAction(ConfirmAction, ETriggerEvent::Started, this, &AStartMainPawn::HandleConfirm);
}

void AStartMainPawn::HandleConfirm(const FInputActionValue& Value)
{
	GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Green, FString::Printf(TEXT("Confirm")));
	Instance->Server_SetControllerPlatform(0, PlatformID);
	OnComplete.ExecuteIfBound(PlatformID);
}

