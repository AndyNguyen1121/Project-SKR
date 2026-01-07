// Fill out your copyright notice in the Description page of Project Settings.


#include "Characters/CharacterInputManager.h"

#include "EnhancedInputComponent.h"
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
	RawMovementInput = Value.Get<FVector2D>();

	DEBUG_LOG(GetOwner()->GetName());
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
	PlayerInput->BindActionInstanceLambda(MovementAction, ETriggerEvent::Canceled,
	[this](const FInputActionInstance& Instance)
	{
		this->RawMovementInput = FVector2D::ZeroVector;
	});
}

