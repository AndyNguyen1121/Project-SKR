// Fill out your copyright notice in the Description page of Project Settings.


#include "Characters/CharacterInputManager.h"

#include "EnhancedInputComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetMathLibrary.h"
#include "ProjectSKR/DebugMacros.h"


// Sets default values for this component's properties
UCharacterInputManager::UCharacterInputManager()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}


// Called when the game starts
void UCharacterInputManager::BeginPlay()
{
	Super::BeginPlay();

	// ...
	
}

void UCharacterInputManager::HandleMovementInput(const FInputActionValue& Value)
{
	if (!IsValid(GetWorld()) || !IsValid(UGameplayStatics::GetPlayerCameraManager(GetWorld(), 0)))
		return;
	
	RawMovementInput = Value.Get<FVector2D>();
	APlayerCameraManager* Camera = UGameplayStatics::GetPlayerCameraManager(GetWorld(), 0);
	FVector2D NormalizedMovementInput = RawMovementInput.GetSafeNormal();

	// Get clamped input
	float ClampedHorizontal = 0.0f;
	if (RawMovementInput.X > 0)
	{
		ClampedHorizontal = 1.0f;
	}
	else if (RawMovementInput.X < 0)
	{
		ClampedHorizontal = -1.0f;
	}
	
	float ClampedVertical = 0.0f;
	if (RawMovementInput.Y > 0)
	{
		ClampedVertical = 1.0f;
	}
	else if (RawMovementInput.Y < 0)
	{
		ClampedVertical = -1.0f;
	}
	MoveAmount = FMath::Clamp(FMath::Abs(ClampedHorizontal), 0, 1);

	// Get local direction
	FVector WorldDirection = Camera->GetActorRightVector() * RawMovementInput.X;
	WorldDirection += Camera->GetActorUpVector() * RawMovementInput.Y;
	WorldDirection.Normalize();

	FVector NormalizedLocalWorldDirection = UKismetMathLibrary::InverseTransformDirection(GetOwner()->GetActorTransform(), WorldDirection);
	NormalizedLocalWorldDirection.Normalize();

	LocalMovementDirection = FVector2D(NormalizedLocalWorldDirection.X, NormalizedLocalWorldDirection.Z);
	
	if (LocalMovementDirection.X > 0)
	{
		LocalMovementDirection.X = 1.0f;
	}
	else if (LocalMovementDirection.X < 0)
	{
		LocalMovementDirection.X = -1.0f;
	}

	if (LocalMovementDirection.Y > 0)
	{
		LocalMovementDirection.Y = 1.0f;
	}
	else if (LocalMovementDirection.Y < 0)
	{
		LocalMovementDirection.Y = -1.0f;
	}
}


// Called every frame
void UCharacterInputManager::TickComponent(float DeltaTime, ELevelTick TickType,
                                           FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}

void UCharacterInputManager::SetupInputs(UEnhancedInputComponent* PlayerInput)
{
	PlayerInput->BindAction(MovementAction, ETriggerEvent::Triggered, this, &UCharacterInputManager::HandleMovementInput);
	PlayerInput->BindActionInstanceLambda(MovementAction, ETriggerEvent::Completed,
	[this](const FInputActionInstance& Instance)
	{
		this->RawMovementInput = FVector2D::ZeroVector;
		this->MoveAmount = 0;
		this->LocalMovementDirection = FVector2D::ZeroVector;
	});
}

