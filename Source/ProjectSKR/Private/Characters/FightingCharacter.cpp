// Fill out your copyright notice in the Description page of Project Settings.

#include "Characters/FightingCharacter.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "Camera/FightingGameCamera.h"
#include "Characters/CharacterBoxManager.h"
#include "Characters/CharacterInputManager.h"
#include "Game/GameState/FightingGameState.h"
#include "Kismet/GameplayStatics.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "ProjectSKR/DebugMacros.h"
#include "StateMachine/Character/CharacterStateMachineManager.h"

UPROPERTY(BlueprintReadOnly)
// Sets default values
AFightingCharacter::AFightingCharacter()
{
	PrimaryActorTick.bCanEverTick = true;

	InputManager = CreateDefaultSubobject<UCharacterInputManager>(FName("CharacterInputManager"));
	StateMachineManager = CreateDefaultSubobject<UCharacterStateMachineManager>(FName("StateMachine"));
	BoxManager = CreateDefaultSubobject<UCharacterBoxManager>(FName("BoxManager"));
}



// Called when the game starts or when spawned
void AFightingCharacter::BeginPlay()
{
	Super::BeginPlay();

	if (APlayerController* PlayerController = Cast<APlayerController>(GetController()))
	{
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PlayerController->GetLocalPlayer()))
		{
			Subsystem->AddMappingContext(InputMappingContext, 0);
		}
	}

	if (HasAuthority())
	{
		BoxManager->Server_CreateBoxPools();
	}

	GetWorld()->SpawnActor(Camera);
}

// Called every frame
void AFightingCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	if (GetCharacterMovement() -> IsFalling())
	{
		GetCapsuleComponent() -> SetCollisionProfileName("Airborne");
	}
	else if (TimeSinceLastJumped > 0.2f)
	{
		GetCapsuleComponent() -> SetCollisionProfileName("Grounded");
	}
	HandleMovement();
	HandleRotation();

	TimeSinceLastJumped += DeltaTime;
}

void AFightingCharacter::HandleJumpInput()
{
	if (GetCharacterMovement()->IsFalling())
		return;
	
	if (!HasAuthority())
	{
		// This is for responsiveness
		TimeSinceLastJumped = 0;
		GetCapsuleComponent() -> SetCollisionProfileName("Airborne");
		FVector LaunchVelocity = GetActorForwardVector() * FMath::Sign(InputManager->LocalMovementDirection.X) * JumpForwardForce;
		LaunchVelocity += FVector::UpVector * JumpVerticalForce;
		LaunchCharacter(LaunchVelocity, true, true);
		
		ServerHandleJumpInput();
		return;
	}

	// This only executes on the server
	TimeSinceLastJumped = 0;
	GetCapsuleComponent() -> SetCollisionProfileName("Airborne");
	FVector LaunchVelocity = GetActorForwardVector() * FMath::Sign(InputManager->LocalMovementDirection.X) * JumpForwardForce;
	LaunchVelocity += FVector::UpVector * JumpVerticalForce;
	
	LaunchCharacter(LaunchVelocity, true, true);
}

void AFightingCharacter::PlayActionAnimation(UAnimMontage* Montage, bool IsPerformingAction, bool CanMove, bool CanJump)
{
	if (!IsValid(Montage))
	{
		DEBUG_ERR("Invalid Montage");
		return;
	}
	
	Server_PlayAnimMontage(Montage);
	bIsPerformingAction = IsPerformingAction;
	bCanMove = CanMove;
	bCanJump = CanJump;

}

void AFightingCharacter::ResetValues(bool IsPerformingAction, bool CanMove, bool CanJump, bool SwitchToIdle)
{
	bIsPerformingAction = IsPerformingAction;
	bCanMove = CanMove;
	bCanJump = CanJump;
	StateMachineManager->SwitchToIdle();
}

void AFightingCharacter::Multicast_PlayAnimMontage_Implementation(UAnimMontage* Montage)
{
	if (!IsValid(Montage))
	{
		DEBUG_ERR("Tried to multicast invalid anim montage");
	}

	PlayAnimMontage(Montage);
}

void AFightingCharacter::ServerHandleJumpInput_Implementation()
{
	HandleJumpInput();
}

void AFightingCharacter::Server_PlayAnimMontage_Implementation(UAnimMontage* Montage)
{
	Multicast_PlayAnimMontage(Montage);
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


void AFightingCharacter::HandleMovement()
{
	if (InputManager->MoveAmount == 0 || !bCanMove)
		return;

	if (InputManager->LocalMovementDirection.Y < 0.0f || InputManager->bIsBlocking)
		return;

	if (IsValid(GetWorld()))
	{
		const FVector CameraRight = UGameplayStatics::GetPlayerCameraManager(GetWorld(), 0)->GetActorRightVector();
		AddMovementInput(CameraRight, 100 * FMath::Sign(InputManager->RawMovementInput.X));
	}
}

void AFightingCharacter::HandleRotation()
{
	if (AFightingGameState* GameState = Cast<AFightingGameState>(GetWorld()->GetGameState<AFightingGameState>()))
	{
		if (IsValid(GameState->GetEnemyPlayer(this)))
		{
			ACharacter* Enemy = GameState->GetEnemyPlayer(this);

			if (Enemy->GetCharacterMovement()->IsFalling() || GetCharacterMovement()->IsFalling())
			{
				return;
			}
			
			FVector DirToEnemy = Enemy->GetActorLocation() - GetActorLocation();
			DirToEnemy.Z = 0;
			DirToEnemy.Normalize();

			SetActorRotation(DirToEnemy.Rotation());
		}
	}
}

UCharacterInputManager* AFightingCharacter::GetInputManager()
{
	return InputManager;
}

UCharacterBoxManager* AFightingCharacter::GetBoxManager()
{
	return BoxManager;
}

UCharacterStateMachineManager* AFightingCharacter::GetStateMachineManager()
{
	return StateMachineManager;
}

