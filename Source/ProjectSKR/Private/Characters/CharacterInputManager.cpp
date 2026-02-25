// Fill out your copyright notice in the Description page of Project Settings.


#include "Characters/CharacterInputManager.h"

#include "EnhancedInputComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetMathLibrary.h"
#include "Net/UnrealNetwork.h"
#include "Characters/FightingCharacter.h"
#include "ProjectSKR/DebugMacros.h"
#include "Structs/BufferedInput.h"
#include "StateMachine/Character/CharacterStateMachineManager.h"


UCharacterInputManager::UCharacterInputManager()
{
	PrimaryComponentTick.bCanEverTick = true;

	SetIsReplicated(true);

	if (AFightingCharacter* Character = Cast<AFightingCharacter>(GetOwner()))
	{
		FightingCharacter = Character;
	}
	else
	{
		DEBUG_ERR("No fighting character found for InputManager.")
	}
}


// Called when the game starts
void UCharacterInputManager::BeginPlay()
{
	Super::BeginPlay();
}

void UCharacterInputManager::HandleMovementInput()
{
	if (!IsValid(GetWorld()) ||
		!IsValid(UGameplayStatics::GetPlayerCameraManager(GetWorld(), 0)) ||
		!FightingCharacter->IsLocallyControlled())
		return;

	FVector2D Input(FVector2D::ZeroVector);
	Input.X = LeftInputValue + RightInputValue;
	Input.Y = UpInputValue + DownInputValue;
	SetRawInput(Input);
	
	APlayerCameraManager* Camera = UGameplayStatics::GetPlayerCameraManager(GetWorld(), 0);
	FVector2D NormalizedMovementInput = RawMovementInput.GetSafeNormal();

	// Get clamped input
	float ClampedHorizontal = 0.0f;
	if (RawMovementInput.X > 0.5)
	{
		ClampedHorizontal = 1.0f;
	}
	else if (RawMovementInput.X < -0.5)
	{
		ClampedHorizontal = -1.0f;
	}
	
	float ClampedVertical = 0.0f;
	if (RawMovementInput.Y > 0.5)
	{
		ClampedVertical = 1.0f;
	}
	else if (RawMovementInput.Y < -0.5)
	{
		ClampedVertical = -1.0f;
	}
	float CalculatedMoveAmount = FMath::Clamp(FMath::Abs(ClampedHorizontal), 0, 1);
	

	// Get local direction
	FVector WorldDirection = Camera->GetActorRightVector() * RawMovementInput.X;
	WorldDirection += FVector::UpVector * RawMovementInput.Y;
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
	InputBuffer.Add(FBufferedInput(EInputType::EIT_Block));
}

void UCharacterInputManager::HandleLightAttackInput(const FInputActionValue& Value)
{
	InputBuffer.Add(FBufferedInput(EInputType::EIT_Light));
}

void UCharacterInputManager::HandleHeavyAttackInput(const FInputActionValue& Value)
{
	InputBuffer.Add(FBufferedInput(EInputType::EIT_Heavy));
}

void UCharacterInputManager::HandleJumpInput(const FInputActionValue& Value)
{
	InputBuffer.Add(FBufferedInput(EInputType::EIT_Jump));
}

void UCharacterInputManager::HandleDashInput(const FInputActionValue& Value)
{
	InputBuffer.Add(FBufferedInput(EInputType::EIT_Dash));
}

void UCharacterInputManager::HandleGrabInput(const FInputActionValue& Value)
{
	InputBuffer.Add(FBufferedInput(EInputType::EIT_Grab));
}

void UCharacterInputManager::TickInputBuffer()
{
	for (FBufferedInput& BufferedInput : InputBuffer)
	{
		BufferedInput.FramesElapsed++;
	}
}


// Called every frame
void UCharacterInputManager::TickComponent(float DeltaTime, ELevelTick TickType,
                                           FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	TickInputBuffer();
	HandleMovementInput();
}

void UCharacterInputManager::SetupInputs(UEnhancedInputComponent* PlayerInput)
{
	PlayerInput->BindActionInstanceLambda(BlockAction, ETriggerEvent::Completed,
	[this](const FInputActionInstance& Instance)
	{
		SetBlockInput(false);
	});

	PlayerInput->BindActionInstanceLambda(MoveLeftAction, ETriggerEvent::Triggered,
	[this](const FInputActionInstance& Instance)
	{
		LeftInputValue = Instance.GetValue().Get<float>();
	});

	PlayerInput->BindActionInstanceLambda(MoveLeftAction, ETriggerEvent::Completed,
	[this](const FInputActionInstance& Instance)
	{
		LeftInputValue = 0;
	});

	PlayerInput->BindActionInstanceLambda(MoveRightAction, ETriggerEvent::Triggered,
	[this](const FInputActionInstance& Instance)
	{
		RightInputValue = Instance.GetValue().Get<float>();
	});

	PlayerInput->BindActionInstanceLambda(MoveRightAction, ETriggerEvent::Completed,
	[this](const FInputActionInstance& Instance)
	{
		RightInputValue = 0;
	});

	PlayerInput->BindActionInstanceLambda(MoveUpAction, ETriggerEvent::Triggered,
	[this](const FInputActionInstance& Instance)
	{
		UpInputValue = Instance.GetValue().Get<float>();
	});

	PlayerInput->BindActionInstanceLambda(MoveUpAction, ETriggerEvent::Completed,
	[this](const FInputActionInstance& Instance)
	{
		UpInputValue = 0;
	});

	PlayerInput->BindActionInstanceLambda(MoveDownAction, ETriggerEvent::Triggered,
	[this](const FInputActionInstance& Instance)
	{
		DownInputValue = Instance.GetValue().Get<float>();
	});

	PlayerInput->BindActionInstanceLambda(MoveDownAction, ETriggerEvent::Completed,
	[this](const FInputActionInstance& Instance)
	{
		DownInputValue = 0;
	});

	PlayerInput->BindAction(BlockAction, ETriggerEvent::Triggered, this, &UCharacterInputManager::HandleBlockInput);
	PlayerInput->BindAction(LightAttackAction, ETriggerEvent::Started, this, &UCharacterInputManager::HandleLightAttackInput);
	PlayerInput->BindAction(HeavyAttackAction, ETriggerEvent::Started, this, &UCharacterInputManager::HandleHeavyAttackInput);
	PlayerInput->BindAction(DashAction, ETriggerEvent::Started, this, &UCharacterInputManager::HandleDashInput);
	PlayerInput->BindAction(GrabAction, ETriggerEvent::Started, this, &UCharacterInputManager::HandleGrabInput);
	PlayerInput->BindAction(JumpAction, ETriggerEvent::Started, FightingCharacter, &AFightingCharacter::HandleJumpInput);
	PlayerInput->BindAction(JumpAction, ETriggerEvent::Started, this, &UCharacterInputManager::HandleJumpInput);
}

void UCharacterInputManager::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(UCharacterInputManager, LocalMovementDirection)
	DOREPLIFETIME(UCharacterInputManager, MoveAmount)
	DOREPLIFETIME(UCharacterInputManager, bIsBlocking)
}

bool UCharacterInputManager::CheckInputsInBuffer(const TArray<EInputType>& InputsToSearch, const int FramesToCheck)
{
	int NumInputsToCheck = InputsToSearch.Num();

	if (NumInputsToCheck == 0 || InputBuffer.Num() == 0)
		return false;

	if (InputBuffer.Num() < NumInputsToCheck)
		return false;

	TSet<EInputType> RemainingInputs(InputsToSearch);

	for (int i = InputBuffer.Num() - 1; i >= 0; --i)
	{
		FBufferedInput BufferedInput = InputBuffer[i];
		if (BufferedInput.FramesElapsed > FramesToCheck)
			break;

		RemainingInputs.Remove(BufferedInput.Input);

		// return true if all inputs are there
		if (RemainingInputs.Num() == 0)
			return true;
	}

	return false;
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

