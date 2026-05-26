// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/UINavigationPawn.h"


// Sets default values
AUINavigationPawn::AUINavigationPawn()
{
 	// Set this pawn to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

// Called when the game starts or when spawned
void AUINavigationPawn::BeginPlay()
{
	Super::BeginPlay();
	
	
}

void AUINavigationPawn::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
	PlayerController = Cast<APlayerController>(GetController());

	if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PlayerController->GetLocalPlayer())) {
		//GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Green, FString::Printf(TEXT("Sub")));
		Subsystem->ClearAllMappings();
		Subsystem->AddMappingContext(InputMapping, 0);
	}

	if (UEnhancedInputComponent* input = Cast<UEnhancedInputComponent>(PlayerInputComponent)) {
		
		AssignBinds(input);
	}
}

// Called every frame
void AUINavigationPawn::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void AUINavigationPawn::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);

}

void AUINavigationPawn::AssignBinds(UEnhancedInputComponent* PlayerInput)
{
	PlayerInput->BindAction(ConfirmAction, ETriggerEvent::Started, this, &AUINavigationPawn::ConfirmSelect);
	PlayerInput->BindAction(BackAction, ETriggerEvent::Started, this, &AUINavigationPawn::BackSelect);
}

void AUINavigationPawn::ConfirmSelect(const FInputActionValue& Value) {
	
}

void AUINavigationPawn::BackSelect(const FInputActionValue& Value) {

	if (PreviousLevel.IsNull()) { return; }
	UGameplayStatics::OpenLevelBySoftObjectPtr(GetWorld(), PreviousLevel);
}

