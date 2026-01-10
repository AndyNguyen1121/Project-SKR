// Fill out your copyright notice in the Description page of Project Settings.

#include "Characters/FightingCharacter.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "Camera/FightingGameCamera.h"
#include "Characters/CharacterInputManager.h"
#include "Kismet/GameplayStatics.h"


// Sets default values
AFightingCharacter::AFightingCharacter()
{
	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	InputManager = CreateDefaultSubobject<UCharacterInputManager>(FName("CharacterInputManager"));
}

// Called when the game starts or when spawned
void AFightingCharacter::BeginPlay()
{
	Super::BeginPlay();
	
	/*if (APlayerController* PlayerController = Cast<APlayerController>(GetController()))
	{
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PlayerController->GetLocalPlayer()))
		{
			Subsystem->AddMappingContext(InputMappingContext, 0);
		}
	}*/

	
}

void AFightingCharacter::HandleHorizontalMovement()
{
	if (InputManager->MoveAmount == 0)
		return;

	UGameplayStatics::GetPlayerCameraManager(GetWorld(), 0);

	
}

// Called every frame
void AFightingCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (InputManager->MoveAmount == 0)
		return;

	if (AFightingGameCamera::MainCamera)
	{
		FVector CameraRight = UGameplayStatics::GetPlayerCameraManager(GetWorld(), 0)->GetActorRightVector();
		AddMovementInput(CameraRight, 100);
	}


}

// Called to bind functionality to input
void AFightingCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent))
	{
		if (InputManager)
		{
			InputManager->SetupInputs(EnhancedInputComponent);
		}
	}
}

UCharacterInputManager* AFightingCharacter::GetInputManager()
{
	return InputManager;
}

