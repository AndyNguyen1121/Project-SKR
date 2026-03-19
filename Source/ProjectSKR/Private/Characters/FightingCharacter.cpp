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
#include "Net/UnrealNetwork.h"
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
	SetCanBeDamaged(true);

	bHitOpponent = false;
	RecoveryAnimFrames = 15;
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
	OnTakePointDamage.AddDynamic(this, &AFightingCharacter::DamageFighter);
}

// Called every frame
void AFightingCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	if (GetCharacterMovement() -> IsFalling())
	{
		GetCapsuleComponent() -> SetCollisionProfileName("Airborne");
	}
	else if (TimeSinceLastJumped > 0.5f)
	{
		GetCapsuleComponent() -> SetCollisionProfileName("Grounded");
	}
	HandleMovement();
	HandleRotation();
	UpdateDirToEnemy();
	TimeSinceLastJumped += DeltaTime;

	while (FixedUpdateAccumulator >= FixedUpdateInterval)
	{
		FixedUpdate();
		FixedUpdateAccumulator -= FixedUpdateInterval;
	}
	FixedUpdateAccumulator += DeltaTime;
}

void AFightingCharacter::FixedUpdate()
{
	HandleStunDuration();
}

void AFightingCharacter::PlayActionAnimation(UAnimMontage* Montage, bool IsPerformingAction, bool CanMove, bool CanJump, bool CanRotate)
{
	if (!IsValid(Montage))
	{
		DEBUG_ERR("Invalid Montage");
		return;
	}
	
	Server_PlayAnimMontage(Montage);
	bIsPerformingAction = IsPerformingAction;
	bCanMove = CanMove;
	Server_SetJumpBool(CanJump);
	Server_SetCanRotate(CanRotate);
}

void AFightingCharacter::ResetValues(bool IsPerformingAction, bool CanMove, bool CanJump, bool SwitchToIdle, bool CanRotate)
{
	bIsPerformingAction = IsPerformingAction;
	bCanMove = CanMove;
	Server_SetJumpBool(CanJump);

	if (SwitchToIdle)
		StateMachineManager->SwitchToIdle();

	Server_SetCanRotate(CanRotate);
	bHitOpponent = false;
}

void AFightingCharacter::Multicast_PlayAnimMontage_Implementation(UAnimMontage* Montage)
{
	if (!IsValid(Montage))
	{
		DEBUG_ERR("Tried to multicast invalid anim montage");
	}
	if (IsValid(GetMesh()))
	{
		GetMesh()->GetAnimInstance()->RootMotionMode = ERootMotionMode::Type::NoRootMotionExtraction;
	}
	StopAnimMontage();
	PlayAnimMontage(Montage);
	
}

void AFightingCharacter::Server_HandleJumpInput_Implementation(int Direction)
{
	TimeSinceLastJumped = 0;
	GetCapsuleComponent() -> SetCollisionProfileName("Airborne");
	FVector LaunchVelocity = GetActorForwardVector() * FMath::Sign(Direction) * JumpForwardForce;
	LaunchVelocity += FVector::UpVector * JumpVerticalForce;
	LaunchCharacter(LaunchVelocity, true, true);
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

void AFightingCharacter::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(AFightingCharacter, bCanJump)
	DOREPLIFETIME(AFightingCharacter, AttackMoveElapsedTime)
	DOREPLIFETIME(AFightingCharacter, AttackMoveDuration)
	DOREPLIFETIME(AFightingCharacter, AttackMoveDesiredDistance)
	DOREPLIFETIME(AFightingCharacter, AttackMoveDistanceTravelled)
	DOREPLIFETIME(AFightingCharacter, AttackMoveStartingLocation)
	DOREPLIFETIME(AFightingCharacter, bCanRotate)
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
	if (!bCanRotate)
		return;
	
	if (AFightingGameState* GameState = Cast<AFightingGameState>(GetWorld()->GetGameState<AFightingGameState>()))
	{
		if (IsValid(GameState->GetEnemyPlayer(this)))
		{
			ACharacter* Enemy = GameState->GetEnemyPlayer(this);

			if (Enemy->GetCharacterMovement()->IsFalling() || GetCharacterMovement()->IsFalling())
			{
				return;
			}
			SetActorRotation(DirToEnemy.Rotation());
		}
	}
}

void AFightingCharacter::HandleStunDuration()
{
	if (!HasAuthority())
		return;
	
	if (StunDuration > 0)
	{
		--StunDuration;

		if (RecoveryAnimFrames == StunDuration)
		{
			StateMachineManager->Multicast_SwitchStateWithString(FName("FDA_Zura_StunLReco"));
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

void AFightingCharacter::Server_SetCanRotate_Implementation(bool CanRotate)
{
	bCanRotate = CanRotate;
}

void AFightingCharacter::UpdateDirToEnemy()
{
	if (AFightingGameState* GameState = Cast<AFightingGameState>(GetWorld()->GetGameState<AFightingGameState>()))
	{
		if (IsValid(GameState->GetEnemyPlayer(this)))
		{
			ACharacter* Enemy = GameState->GetEnemyPlayer(this);
			DirToEnemy = Enemy->GetActorLocation() - GetActorLocation();
			DirToEnemy.Z = 0;
			DirToEnemy.Normalize();
		}
	}
}

void AFightingCharacter::ProcessDamage(FAttackAttributes AttackAttributes, AActor* EnemyActor)
{
	Server_ProcessDamage(AttackAttributes, EnemyActor);
}

void AFightingCharacter::Server_ProcessDamage_Implementation(FAttackAttributes AttackAttributes, AActor* EnemyActor)
{
	FVector HitDirection = GetActorLocation() - EnemyActor->GetActorLocation();
	HitDirection.Z = 0;
	HitDirection.Normalize();
	FHitResult Hit;
	UGameplayStatics::ApplyPointDamage(
		this,
		10,
		HitDirection,
		Hit,
		GetOwner()->GetInstigatorController(),
		EnemyActor->GetOwner(),
		AttackAttributes.DamageType->StaticClass());

	StunDuration = AttackAttributes.StunDuration;
}


void AFightingCharacter::DamageFighter(AActor* DamagedActor, float Damage,
                                       AController* InstigatedBy, FVector HitLocation, UPrimitiveComponent* FHitComponent, FName BoneName,
                                       FVector ShotFromDirection, const UDamageType* DamageType, AActor* DamageCauser)
{
	DEBUG_ERR("YESS")
	StateMachineManager->Multicast_SwitchStateWithString(FName("FDA_Zura_Stun_L"));
}

void AFightingCharacter::Client_AddActorOffset_Implementation(const FVector& Delta)
{
	FHitResult Hit;
	GetCharacterMovement()->SafeMoveUpdatedComponent(Delta, GetActorRotation(), true, Hit);
}

void AFightingCharacter::Server_SetAttackMoveElapsedTime_Implementation(float NewElapsedTime)
{
	AttackMoveElapsedTime = NewElapsedTime;
}

void AFightingCharacter::Server_SetAttackMoveDuration_Implementation(float NewDuration)
{
	AttackMoveDuration = NewDuration;
}

void AFightingCharacter::Server_SetAttackMoveDesiredDistance_Implementation(const FVector& NewDistance)
{
	AttackMoveDesiredDistance = NewDistance;
}

void AFightingCharacter::Server_SetAttackMoveDistanceTravelled_Implementation(const FVector& NewDistanceTravelled)
{
	AttackMoveDistanceTravelled = NewDistanceTravelled;
}

void AFightingCharacter::Server_SetAttackMoveStartingLocation_Implementation(const FVector& NewLocation)
{
	AttackMoveStartingLocation = NewLocation;
}

void AFightingCharacter::Server_AddActorWorldOffset_Implementation(FVector Offset)
{
	AddActorWorldOffset(Offset, true);
}

void AFightingCharacter::Server_SetJumpBool_Implementation(bool CanJump)
{
	bCanJump = CanJump;
}

