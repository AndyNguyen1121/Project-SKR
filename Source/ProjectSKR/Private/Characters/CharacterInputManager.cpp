// Fill out your copyright notice in the Description page of Project Settings.


#include "Characters/CharacterInputManager.h"
#include "EnhancedInputComponent.h"
#include "Characters/CharacterCombatManager.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetMathLibrary.h"
#include "Net/UnrealNetwork.h"
#include "Characters/FightingCharacter.h"
#include "DataAssets/FightingCharacterDataAsset.h"
#include "Materials/MaterialExpressionOperator.h"
#include "ProjectSKR/DebugMacros.h"
#include "Structs/BufferedInput.h"
#include "StateMachine/Character/CharacterStateMachineManager.h"
#include "UI/PauseMenu.h"
#include "Game/GameState/FightingGameState.h"


UCharacterInputManager::UCharacterInputManager()
{
	PrimaryComponentTick.bCanEverTick = true;
	SetIsReplicatedByDefault(true);
	if (AFightingCharacter* Character = Cast<AFightingCharacter>(GetOwner()))
	{
		FightingCharacterOwner = Character;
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
	CachedCamera =  UGameplayStatics::GetPlayerCameraManager(GetWorld(), 0);
	
	APawn* PawnOwner = Cast<APawn>(GetOwner());
	if (PawnOwner)
	{
		CachedPawn = PawnOwner;
		CachedPC = Cast<APlayerController>(PawnOwner->GetController());
	}
	
	AddTickPrerequisiteActor(FightingCharacterOwner);

	InputBuffer.Reserve(30);
}

void UCharacterInputManager::HandleMovementInput()
{
	if (!IsValid(GetWorld()) ||
		!IsValid(UGameplayStatics::GetPlayerCameraManager(GetWorld(), 0)) ||
		!FightingCharacterOwner->IsLocallyControlled())
		return;

	FVector2D Input(FVector2D::ZeroVector);
	Input.X = LeftInputValue + RightInputValue;
	Input.Y = UpInputValue + DownInputValue;
	RawMovementInput = Input;
	Server_SetRawInput(Input);
	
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
	FVector2D CalculatedClampedDirection(ClampedHorizontal, ClampedVertical);
	ClampedMovementDirection = CalculatedClampedDirection;
	Server_SetClampedMovementDirection(CalculatedClampedDirection);
	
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
	
	LocalMovementDirection = CalculatedLocalMovementDirection;
	Server_SetLocalInputDirection(CalculatedLocalMovementDirection);
	Server_SetMoveAmount(CalculatedMoveAmount);
}

void UCharacterInputManager::EnableBlock(const FInputActionValue& Value)
{
	if (!FightingCharacterOwner->IsLocallyControlled())
		return;
	
	FightingCharacterOwner->GetCombatManager()->bIsBlocking = true;
	Server_SetBlockInput(true);
}

void UCharacterInputManager::DisableBlock(const FInputActionValue& Value)
{
	if (!FightingCharacterOwner->IsLocallyControlled())
		return;
	
	FightingCharacterOwner->GetCombatManager()->bIsBlocking = false;
	Server_SetBlockInput(false);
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

void UCharacterInputManager::HandleSpecialInput(const FInputActionValue& Value)
{
	InputBuffer.Add(FBufferedInput(EInputType::EIT_Special));
}

void UCharacterInputManager::TickInputBuffer()
{
	for (FBufferedInput& BufferedInput : InputBuffer)
	{
		BufferedInput.FramesElapsedSincePressed++;

		if (BufferedInput.bIsBeingHeld)
			BufferedInput.FramesHeld++;
	}
}

void UCharacterInputManager::BindVerticalMovementAxisInput(UEnhancedInputComponent* InputComponent, UInputAction* InputAction,
                                                   float* Value, EInputType AxisType)
{
	if (!IsValid(InputComponent) || !IsValid(InputAction) || !Value)
		return;

	InputComponent->BindActionValueLambda(InputAction, ETriggerEvent::Started, [Value, this, AxisType](const FInputActionValue& InputValue)
	{
		*Value = InputValue.Get<float>();

		FBufferedInput* PreviousHeld = InputBuffer.FindByPredicate([](const FBufferedInput& Input)
		{
			if (Input.Input == EInputType::EIT_Left || Input.Input == EInputType::EIT_Right)
			{
				return false;
			}
			return Input.bIsBeingHeld;
		});
		
		if (PreviousHeld)
			PreviousHeld->bIsBeingHeld = false;

		FBufferedInput NewInput;
		NewInput.Input = AxisType;
		NewInput.bIsBeingHeld = true;
		NewInput.FramesHeld = 0;
		InputBuffer.Add(NewInput);
	});

	InputComponent->BindActionValueLambda(InputAction, ETriggerEvent::Completed, [Value, this](const FInputActionValue& InputValue)
	{
		*Value = 0;

		FBufferedInput* PreviousHeld = InputBuffer.FindByPredicate([](const FBufferedInput& Input)
		{
			if (Input.Input == EInputType::EIT_Left || Input.Input == EInputType::EIT_Right)
			{
				return false;
			}
			return Input.bIsBeingHeld;
		});
		
		if (PreviousHeld)
			PreviousHeld->bIsBeingHeld = false;
	});
}

void UCharacterInputManager::BindHorizontalMovementAxisInput(UEnhancedInputComponent* InputComponent, UInputAction* InputAction,
												   float* Value, FString Direction)
{
	if (!IsValid(InputComponent) || !IsValid(InputAction) || !Value)
		return;
	
	InputComponent->BindActionValueLambda(InputAction, ETriggerEvent::Started, [this, Direction, Value](const FInputActionValue& InputValue)
	{
		*Value = InputValue.Get<float>();
		

		if (!CachedPawn || !CachedCamera || !FightingCharacterOwner)
		{
			return;
		}
		
		
		FBufferedInput* PreviousHeld = InputBuffer.FindByPredicate([](const FBufferedInput& Input)
		{
			if (Input.Input == EInputType::EIT_Up || Input.Input == EInputType::EIT_Down)
			{
				return false;
			}
			return Input.bIsBeingHeld;
		});
			
		if (PreviousHeld)
			PreviousHeld->bIsBeingHeld = false;
		
		FBufferedInput NewInput;
		NewInput.Input = TEXT("Right") == Direction ? EInputType::EIT_Right : EInputType::EIT_Left;
		NewInput.bIsBeingHeld = true;
		InputBuffer.Add(NewInput);
		
	});
	
	InputComponent->BindActionValueLambda(InputAction, ETriggerEvent::Completed, [this, Value, Direction](const FInputActionValue& InputValue)
	{
		*Value = 0;

		FBufferedInput* PreviousHeld = InputBuffer.FindByPredicate([](const FBufferedInput& Input)
		{
			if (Input.Input == EInputType::EIT_Up || Input.Input == EInputType::EIT_Down)
			{
				return false;
			}
			return Input.bIsBeingHeld;
		});
		
		if (PreviousHeld)
			PreviousHeld->bIsBeingHeld = false;
	});
}

int UCharacterInputManager::FindLastInput(EInputType InputType)
{
	for (int32 i = InputBuffer.Num() - 1; i >= 0; --i)
	{
		if (InputBuffer[i].Input == InputType)
		{
			return i; 
		}
	}

	return INDEX_NONE; 
}

void UCharacterInputManager::TriggerPause(const FInputActionValue& Value)
{
	if(FightingCharacterOwner->CachedGameState->GetGameType() != EGameType::Online)
		FightingCharacterOwner->CachedGameState->UpdateGameState(FightingCharacterOwner->PauseMenuWidget->IsVisible() ? EGameState::Playing : EGameState::Paused);
}

/*void UCharacterInputManager::PauseHoldFill(const FInputActionInstance& Value)
{
	GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Purple, FString::Printf(TEXT("From Pause Menu")));
	
	FightingCharacterOwner->CachedGameState->UpdateGameState(FightingCharacterOwner->PauseMenuWidget->IsVisible() ? EGameState::Playing : EGameState::Paused);

	if (FightingCharacterOwner->PauseMenuWidget->IsVisible()) {
		Value.GetElapsedTime();
	}
}*/

void UCharacterInputManager::ConsumeInput(const TArray<EInputType>& InputsToRemove)
{
	int NumInputsToCheck = InputsToRemove.Num();
	
	if (InputBuffer.Num() < NumInputsToCheck || NumInputsToCheck < 0)
		return;
	
	for (int32 i = InputBuffer.Num() - 1; i >= 0; --i)
	{
		EInputType InputType = InputBuffer[i].Input;

		if (InputType == EInputType::EIT_Left ||
			InputType == EInputType::EIT_Right ||
			InputType == EInputType::EIT_Up ||
			InputType == EInputType::EIT_Down ||
			InputType == EInputType::EIT_Neutral)
		{
			continue; // keep movement and neutral
		}

		if (InputsToRemove.Contains(InputType))
		{
			InputBuffer[i].bIsConsumed = true;
		}
	}
}

int UCharacterInputManager::GetCameraInputDir() const
{
	if (LocalMovementDirection.X == 0)
	{
		return 0;
	}

	return (ClampedMovementDirection.X < 0) ? -1 : 1;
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
	}
	FixedUpdateAccumulator += DeltaTime;
	
}

void UCharacterInputManager::SetupInputs(UEnhancedInputComponent* PlayerInput)
{
	PlayerInput->BindActionInstanceLambda(BlockAction, ETriggerEvent::Completed,
	[this](const FInputActionInstance& Instance)
	{
		Server_SetBlockInput(false);
	});
	
	APlayerCameraManager* Camera = UGameplayStatics::GetPlayerCameraManager(GetWorld(), 0);
	BindHorizontalMovementAxisInput(PlayerInput, MoveLeftAction, &LeftInputValue, FString("Left"));
	BindHorizontalMovementAxisInput(PlayerInput, MoveRightAction, &RightInputValue, FString("Right"));
	BindVerticalMovementAxisInput(PlayerInput, MoveUpAction, &UpInputValue, EInputType::EIT_Up);
	BindVerticalMovementAxisInput(PlayerInput, MoveDownAction, &DownInputValue, EInputType::EIT_Down);

	PlayerInput->BindAction(BlockAction, ETriggerEvent::Started, this, &UCharacterInputManager::EnableBlock);
	PlayerInput->BindAction(BlockAction, ETriggerEvent::Completed, this, &UCharacterInputManager::DisableBlock);
	PlayerInput->BindAction(LightAttackAction, ETriggerEvent::Started, this, &UCharacterInputManager::HandleLightAttackInput);
	PlayerInput->BindAction(HeavyAttackAction, ETriggerEvent::Started, this, &UCharacterInputManager::HandleHeavyAttackInput);
	PlayerInput->BindAction(DashAction, ETriggerEvent::Started, this, &UCharacterInputManager::HandleDashInput);
	PlayerInput->BindAction(GrabAction, ETriggerEvent::Started, this, &UCharacterInputManager::HandleGrabInput);
	PlayerInput->BindAction(SpecialAttackAction, ETriggerEvent::Started, this, &UCharacterInputManager::HandleSpecialInput);
	PlayerInput->BindAction(JumpAction, ETriggerEvent::Started, this, &UCharacterInputManager::HandleJumpInput);
	PlayerInput->BindAction(PauseAction, ETriggerEvent::Started, this, &UCharacterInputManager::TriggerPause);
}

void UCharacterInputManager::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(UCharacterInputManager, LocalMovementDirection)
	DOREPLIFETIME(UCharacterInputManager, MoveAmount)
	DOREPLIFETIME(UCharacterInputManager, ClampedMovementDirection)
}

void UCharacterInputManager::CleanupExpiredInputs(int MaxFrames)
{
	for (int i = InputBuffer.Num() - 1; i >= 0; --i)
	{
		if (InputBuffer[i].FramesElapsedSincePressed > MaxFrames && !InputBuffer[i].bIsBeingHeld)
		{
			InputBuffer.RemoveAt(i);
		}
	}
}

void UCharacterInputManager::Server_SetClampedMovementDirection_Implementation(FVector2D Direction)
{
	ClampedMovementDirection = Direction;
}

bool UCharacterInputManager::CheckIfInputExists(EInputType Input, int32 FramesToCheck)
{
	for (int32 i = 0; i < InputBuffer.Num(); ++i)
	{
		if (InputBuffer[i].Input == Input && InputBuffer[i].FramesElapsedSincePressed <= FramesToCheck)
		{
			return true;
		}
	}
	return false;
}

bool UCharacterInputManager::CheckInputCriteria(const UFightingCharacterDataAsset* DataAsset)
{
	if (!FightingCharacterOwner || !FightingCharacterOwner->IsLocallyControlled() || !DataAsset)
		return false;
	
	CleanupExpiredInputs(300);

	// If input exemption is part of buffer, return false
	if (CheckInputExemptions(DataAsset->InputExemptions, DataAsset->FrameInputWindow))
		return false;

	// Check multiple input combinations
	if (DataAsset->bUseMultiBindInputs)
	{
		bool CombinationFound = false;

		for (FMultiBindInput InputsToSearch : DataAsset->RequiredMultiBindInputs)
		{
			if (CheckInputsInBuffer(InputsToSearch.ValidInputs, DataAsset->FrameInputWindow, DataAsset))
			{
				CombinationFound = true;
				break;
			}
		}
		return CombinationFound;
	}

	// else check inputs normally
	return CheckInputsInBuffer(DataAsset->RequiredInputs, DataAsset->FrameInputWindow, DataAsset);
}

EInputType UCharacterInputManager::GetDirectionalInputInBuffer(EInputType InputType)
{
	if (InputType != EInputType::EIT_Right && InputType != EInputType::EIT_Left)
	{
		DEBUG_ERR("PASSED IN INVALID INPUT TYPE TO CHECK DIRECTIONAL");
		return EInputType::EIT_Forward;
	}

	FVector DotA = FVector::ZeroVector;
	FVector DotB = FightingCharacterOwner->GetDirectionToEnemy();
	DotA = InputType == EInputType::EIT_Right ? this->CachedCamera->GetActorRightVector() : -this->CachedCamera->GetActorRightVector();

	float DotProduct = FVector::DotProduct(DotA, DotB);

	if (DotProduct >= 0.f)
	{
		return EInputType::EIT_Forward;
	}
	else
	{
		return EInputType::EIT_Back;
	}
	
}

bool UCharacterInputManager::CheckInputExemptions(TArray<EInputType> Exemptions, int FramesToCheck)
{
	TArray<EInputType> InputsToCheck;
	for (int i = InputBuffer.Num() - 1; i >= 0; --i)
	{
		if ((InputBuffer[i].FramesElapsedSincePressed < FramesToCheck || InputBuffer[i].bIsBeingHeld)
			&& Exemptions.Contains(InputBuffer[i].Input))
		{
			return true;
		}
	}
	return false;
}

bool UCharacterInputManager::CheckInputsInBuffer(const TArray<EInputType>& InputsToSearch, const int FramesToCheck, const UFightingCharacterDataAsset* DataAsset)
{
	int NumInputsToCheck = InputsToSearch.Num();

	if (NumInputsToCheck == 0)
		return true;

	// Make a copy of InputsToSearch to remove EIT_Neutral from list as needed
	TArray<EInputType> CopyOfInputsToSearch(InputsToSearch);

	// SPECIAL CASE: Account for neutral input
	if (InputsToSearch.Contains(EInputType::EIT_Neutral))
	{
		if (!ClampedMovementDirection.IsNearlyZero())
		{
			return false;
		}
		
		NumInputsToCheck -= 1;
		CopyOfInputsToSearch.Remove(EInputType::EIT_Neutral);
	}

	if (InputBuffer.Num() < NumInputsToCheck || InputBuffer.Num() == 0)
		return false;

	bool bRequiresDirectionalInput = 
	CopyOfInputsToSearch.Contains(EInputType::EIT_Left)  ||
	CopyOfInputsToSearch.Contains(EInputType::EIT_Back)  ||
	CopyOfInputsToSearch.Contains(EInputType::EIT_Up)    ||
	CopyOfInputsToSearch.Contains(EInputType::EIT_Down);

	if (bRequiresDirectionalInput && ClampedMovementDirection.IsNearlyZero())
		return false;
	
	for (int i = 0; i < InputBuffer.Num(); ++i)
	{

		if (!InputBuffer[i].bIsConsumed && (InputBuffer[i].FramesElapsedSincePressed <= FramesToCheck || InputBuffer[i].bIsBeingHeld))
		{
			if (CopyOfInputsToSearch.Contains(InputBuffer[i].Input))
			{
				CopyOfInputsToSearch.Remove(InputBuffer[i].Input);
			}
			else if ((InputBuffer[i].Input == EInputType::EIT_Left || InputBuffer[i].Input == EInputType::EIT_Right))
			{
				EInputType DirectionalInput = GetDirectionalInputInBuffer(InputBuffer[i].Input);
	
				if (CopyOfInputsToSearch.Contains(DirectionalInput))
				{
					CopyOfInputsToSearch.Remove(DirectionalInput);
				}
			}
		}
		
		// SUCCESS: consume inputs if check is successful
		if (CopyOfInputsToSearch.Num() == 0)
		{
			ConsumeInput(InputsToSearch);
			return true;
		}
	}

	return false;
}

void UCharacterInputManager::Server_SetBlockInput_Implementation(bool IsBlocking)
{
	FightingCharacterOwner->GetCombatManager()->bIsBlocking = IsBlocking;
}

void UCharacterInputManager::Server_SetRawInput_Implementation(FVector2D Input)
{
	RawMovementInput = Input;
}

void UCharacterInputManager::Server_SetMoveAmount_Implementation(float Value)
{
	MoveAmount = Value;
}

void UCharacterInputManager::Server_SetLocalInputDirection_Implementation(FVector2D Input)
{
	LocalMovementDirection = Input;
}


void UCharacterInputManager::DebugAttack()
{
#if !UE_BUILD_SHIPPING
	const FInputActionValue Value;
	HandleLightAttackInput(Value);
#endif
}
