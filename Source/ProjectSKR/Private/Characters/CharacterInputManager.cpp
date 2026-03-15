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
		//Character->LandedDelegate.AddDynamic(this, &UCharacterInputManager::ClearBufferOnLanded);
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
	CachedPC = UGameplayStatics::GetPlayerController(GetWorld(), 0);
	CachedCamera =  UGameplayStatics::GetPlayerCameraManager(GetWorld(), 0);
	CachedPawn = CachedPC->GetPawn();
	AddTickPrerequisiteActor(FightingCharacter);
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
	
	if (CalculatedLocalMovementDirection.X > 0.5)
	{
		CalculatedLocalMovementDirection.X = 1.0;
	}
	else if (CalculatedLocalMovementDirection.X < -0.5)
	{
		CalculatedLocalMovementDirection.X = -1.0;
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

void UCharacterInputManager::BindVerticalMovementAxisInput(UEnhancedInputComponent* InputComponent, UInputAction* InputAction,
                                                   float* Value, EInputType AxisType)
{
	if (!IsValid(InputComponent) || !IsValid(InputAction) || !Value)
		return;

	InputComponent->BindActionValueLambda(InputAction, ETriggerEvent::Triggered, [Value, this, AxisType](const FInputActionValue& InputValue)
	{
		*Value = InputValue.Get<float>();
		this->InputBuffer.Add(FBufferedInput(AxisType));
	});

	InputComponent->BindActionValueLambda(InputAction, ETriggerEvent::Completed, [Value](const FInputActionValue& InputValue)
	{
		*Value = 0;
	});
}

void UCharacterInputManager::BindHorizontalMovementAxisInput(UEnhancedInputComponent* InputComponent, UInputAction* InputAction,
												   float* Value, FString Direction)
{
	if (!IsValid(InputComponent) || !IsValid(InputAction) || !Value)
		return;
	
	InputComponent->BindActionValueLambda(InputAction, ETriggerEvent::Triggered, [this, Direction, Value](const FInputActionValue& InputValue)
	{
		*Value = InputValue.Get<float>();
		
		if (!CachedPawn || !CachedCamera || !FightingCharacter)
			return;
		
		FVector DotA = FVector::ZeroVector;
		FVector DotB = FightingCharacter->DirToEnemy;
		
		DotA = Direction == TEXT("Right") ? this->CachedCamera->GetActorRightVector() : -this->CachedCamera->GetActorRightVector();
		float DotProduct = UKismetMathLibrary::Dot_VectorVector(DotA, DotB);
		if (DotProduct > 0)
		{
			this->InputBuffer.Add(FBufferedInput(EInputType::EIT_Forward));
		}
		else if (DotProduct < 0)
		{
			this->InputBuffer.Add(FBufferedInput(EInputType::EIT_Back));
		}

		
	});

	InputComponent->BindActionValueLambda(InputAction, ETriggerEvent::Completed, [this, Value, Direction](const FInputActionValue& InputValue)
	{
		*Value = 0;
	});
}


void UCharacterInputManager::FixedUpdate()
{
	TickInputBuffer();
}

// Called every frame
void UCharacterInputManager::TickComponent(float DeltaTime, ELevelTick TickType,
                                           FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
	HandleMovementInput();
	
	while (FixedUpdateAccumulator >= FixedUpdateInterval)
	{
		FixedUpdate();
		FixedUpdateAccumulator -= FixedUpdateInterval;
		CleanupExpiredInputs(300);
	}
	FixedUpdateAccumulator += DeltaTime;
	
}

void UCharacterInputManager::SetupInputs(UEnhancedInputComponent* PlayerInput)
{
	PlayerInput->BindActionInstanceLambda(BlockAction, ETriggerEvent::Completed,
	[this](const FInputActionInstance& Instance)
	{
		SetBlockInput(false);
	});
	
	APlayerCameraManager* Camera = UGameplayStatics::GetPlayerCameraManager(GetWorld(), 0);
	BindHorizontalMovementAxisInput(PlayerInput, MoveLeftAction, &LeftInputValue, FString("Left"));
	BindHorizontalMovementAxisInput(PlayerInput, MoveRightAction, &RightInputValue, FString("Right"));
	BindVerticalMovementAxisInput(PlayerInput, MoveUpAction, &UpInputValue, EInputType::EIT_Up);
	BindVerticalMovementAxisInput(PlayerInput, MoveDownAction, &DownInputValue, EInputType::EIT_Down);

	PlayerInput->BindAction(BlockAction, ETriggerEvent::Triggered, this, &UCharacterInputManager::HandleBlockInput);
	PlayerInput->BindAction(LightAttackAction, ETriggerEvent::Started, this, &UCharacterInputManager::HandleLightAttackInput);
	PlayerInput->BindAction(HeavyAttackAction, ETriggerEvent::Started, this, &UCharacterInputManager::HandleHeavyAttackInput);
	PlayerInput->BindAction(DashAction, ETriggerEvent::Started, this, &UCharacterInputManager::HandleDashInput);
	PlayerInput->BindAction(GrabAction, ETriggerEvent::Started, this, &UCharacterInputManager::HandleGrabInput);
	//PlayerInput->BindAction(JumpAction, ETriggerEvent::Started, FightingCharacter, &AFightingCharacter::PerformJump);
	PlayerInput->BindAction(JumpAction, ETriggerEvent::Started, this, &UCharacterInputManager::HandleJumpInput);
}

void UCharacterInputManager::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(UCharacterInputManager, LocalMovementDirection)
	DOREPLIFETIME(UCharacterInputManager, MoveAmount)
	DOREPLIFETIME(UCharacterInputManager, bIsBlocking)
	DOREPLIFETIME(UCharacterInputManager, InputBuffer)
}

void UCharacterInputManager::CleanupExpiredInputs(int MaxFrames)
{
	for (int i = InputBuffer.Num() - 1; i >= 0; --i)
	{
		if (InputBuffer[i].FramesElapsed > MaxFrames)
		{
			InputBuffer.RemoveAt(i);
		}
	}
}

bool UCharacterInputManager::CheckInputsInBuffer(const TArray<EInputType>& InputsToSearch, const int FramesToCheck)
{
	if (!FightingCharacter || !FightingCharacter->IsLocallyControlled())
		return false;
	
	int NumInputsToCheck = InputsToSearch.Num();

	if (NumInputsToCheck == 0 || InputBuffer.Num() == 0)
		return false;

	if (InputBuffer.Num() < NumInputsToCheck)
		return false;

	for (int i = InputBuffer.Num() - 1; i >= 0; --i)
	{
		if (i - NumInputsToCheck < 0)
		{
			return false;
		}
		
		TSet<EInputType> InputsToCheck;
		TArray<FBufferedInput> DirectionalInputsToCheck;

		for (int j = 0; j < NumInputsToCheck; ++j)
		{
			if (InputBuffer[i - j].Input == EInputType::EIT_Right || InputBuffer[i - j].Input == EInputType::EIT_Left)
			{
				DirectionalInputsToCheck.Add(InputBuffer[i - j]);
			}
			else
			{
				InputsToCheck.Add(InputBuffer[i - j].Input);
			}

			if (InputBuffer[i - j].FramesElapsed > FramesToCheck)
				return false;
		}

		bool bAllFound = true;
		for (EInputType Input : InputsToSearch)
		{
			if (Input == EInputType::EIT_Back || Input == EInputType::EIT_Forward)
			{
				bool foundDirectionalInput = false;
				int32 indexToCheck = -1;
				
				for (int32 directionalIndex = 0; directionalIndex < DirectionalInputsToCheck.Num(); ++directionalIndex)
				{
					EInputType InputToCheck;

					FVector CameraRight = CachedCamera->GetActorRightVector();

					if (DirectionalInputsToCheck[directionalIndex].Input == EInputType::EIT_Right)
					{
						InputToCheck = EInputType::EIT_Forward;
					}
					else
					{
						InputToCheck = EInputType::EIT_Back;
					}
					
					
					CONSOLE_ERR(TEXT("Vector: %f"), FVector::DotProduct(CameraRight, FightingCharacter->DirToEnemy));

					/*if (DirectionalInputsToCheck[directionalIndex].Input == EInputType::EIT_Right)
					{
						InputToCheck = FVector::DotProduct(CameraRight, FightingCharacter->DirToEnemy) > 0 ? EInputType::EIT_Forward : EInputType::EIT_Back ;
					}
					else
					{
						InputToCheck = FVector::DotProduct(-CameraRight, FightingCharacter->DirToEnemy) < 0 ? EInputType::EIT_Back : EInputType::EIT_Forward;
					}*/
					
					if (InputToCheck == Input)
					{
						foundDirectionalInput = true;
						indexToCheck = directionalIndex;
						break;
					}
				}

				// HOLYLYYYY FUCK
				if (!foundDirectionalInput
					|| DirectionalInputsToCheck[indexToCheck].FramesElapsed > FramesToCheck
					|| FightingCharacter->GetInputManager()->LocalMovementDirection.IsNearlyZero())
				{
					bAllFound = false;
					break;
				}
			}
			else if (!InputsToCheck.Contains(Input))
			{
				bAllFound = false;
				break;
			}
			
		}

		if (bAllFound)
		{
			InputBuffer.RemoveAt(i - NumInputsToCheck + 1, NumInputsToCheck);
			return true;
		}
			
		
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

