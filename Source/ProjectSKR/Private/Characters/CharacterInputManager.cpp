// Fill out your copyright notice in the Description page of Project Settings.


#include "Characters/CharacterInputManager.h"

#include "EnhancedInputComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetMathLibrary.h"
#include "Net/UnrealNetwork.h"
#include "Characters/FightingCharacter.h"
#include "ProjectSKR/DebugMacros.h"
#include "StateMachine/Character/CharacterStateMachineManager.h"


// Sets default values for this component's properties
UCharacterInputManager::UCharacterInputManager()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	SetIsReplicated(true);

	if (AFightingCharacter* Character = Cast<AFightingCharacter>(GetOwner()))
	{
		FightingCharacter = Character;
	}
	else
	{
		DEBUG_ERR("No fighting character found.")
	}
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
	SetRawInput(Value.Get<FVector2D>());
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
	float CalculatedMoveAmount = FMath::Clamp(FMath::Abs(ClampedHorizontal), 0, 1);
	

	// Get local direction
	FVector WorldDirection = Camera->GetActorRightVector() * RawMovementInput.X;
	WorldDirection += Camera->GetActorUpVector() * RawMovementInput.Y;
	WorldDirection.Z = 0;
	WorldDirection.Normalize();

	FVector NormalizedLocalWorldDirection = UKismetMathLibrary::InverseTransformDirection(GetOwner()->GetActorTransform(), WorldDirection);
	NormalizedLocalWorldDirection.Normalize();

	FVector2D CalculatedLocalMovementDirection = FVector2D(NormalizedLocalWorldDirection.X, ClampedVertical);
	
	if (CalculatedLocalMovementDirection.X > 0)
	{
		CalculatedLocalMovementDirection.X = 1.0f;
	}
	else if (CalculatedLocalMovementDirection.X < 0)
	{
		CalculatedLocalMovementDirection.X = -1.0f;
	}

	SetLocalInputDirection(CalculatedLocalMovementDirection);
	SetMoveAmount(CalculatedMoveAmount);
}

void UCharacterInputManager::HandleBlockInput(const FInputActionValue& Value)
{
	SetBlockInput(true);
}

void UCharacterInputManager::HandleAttackInput(const FInputActionValue& Value)
{
	FightingCharacter->GetStateMachineManager()->SwitchStateWithString(FName("FDA_Zura_NL"));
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
		SetRawInput(FVector2D::ZeroVector);
		SetMoveAmount(0);
		SetLocalInputDirection(FVector2D::ZeroVector);
	});
	
	PlayerInput->BindAction(BlockAction, ETriggerEvent::Triggered, this, &UCharacterInputManager::HandleBlockInput);
	PlayerInput->BindActionInstanceLambda(BlockAction, ETriggerEvent::Completed,
	[this](const FInputActionInstance& Instance)
	{
		SetBlockInput(false);
	});

	PlayerInput->BindAction(LightAttackAction, ETriggerEvent::Started, this, &UCharacterInputManager::HandleAttackInput);
	PlayerInput->BindAction(JumpAction, ETriggerEvent::Started, FightingCharacter, &AFightingCharacter::ServerHandleJumpInput);
}

void UCharacterInputManager::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(UCharacterInputManager, LocalMovementDirection)
	DOREPLIFETIME(UCharacterInputManager, MoveAmount)
	DOREPLIFETIME(UCharacterInputManager, bIsBlocking)
}

void UCharacterInputManager::SetBlockInput_Implementation(bool IsBlocking)
{
	bIsBlocking = IsBlocking;
}

void UCharacterInputManager::SetRawInput_Implementation(FVector2D Input)
{
	RawMovementInput = Input;
}

void UCharacterInputManager::SetMoveAmount_Implementation(float Value)
{
	MoveAmount = Value;
}

void UCharacterInputManager::SetLocalInputDirection_Implementation(FVector2D Input)
{
	LocalMovementDirection = Input;
}

