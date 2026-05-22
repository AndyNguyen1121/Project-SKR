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
	if (UEnhancedInputComponent* input = Cast<UEnhancedInputComponent>(PlayerInputComponent)) {
		GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Green, FString::Printf(TEXT("From Method Input Comp")));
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
	//NewController->CreateInputComponent(ICClass);

	//GetWorldTimerManager().SetTimerForNextTick([this]() {
		GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Green, FString::Printf(TEXT("Possessed")));

		PlayerController = Cast<APlayerController>(GetController());

		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PlayerController->GetLocalPlayer())) {
			GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Green, FString::Printf(TEXT("Sub")));
			Subsystem->ClearAllMappings();
			Subsystem->AddMappingContext(InputMapping, 0);
		}
		
		//});
}

void AUINavigationPawn::AssignBinds(UEnhancedInputComponent* PlayerInput)
{
	GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Red, FString::Printf(TEXT("Binding")));

	PlayerInput->BindAction(ConfirmAction, ETriggerEvent::Started, this, &AUINavigationPawn::ConfirmSelect);
}

void AUINavigationPawn::ConfirmSelect(const FInputActionValue& Value) {
	GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Magenta, FString::Printf(TEXT("From Super Class")));
}

