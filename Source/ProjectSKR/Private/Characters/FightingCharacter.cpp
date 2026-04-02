// Fill out your copyright notice in the Description page of Project Settings.

#include "Characters/FightingCharacter.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "Blueprint/UserWidget.h"
#include "Camera/FightingGameCamera.h"
#include "Characters/CharacterBoxManager.h"
#include "Characters/CharacterInputManager.h"
#include "Game/GameState/FightingGameState.h"
#include "Kismet/GameplayStatics.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/KismetMathLibrary.h"
#include "Misc/Easing.h"
#include "Net/UnrealNetwork.h"
#include "ProjectSKR/DebugMacros.h"
#include "StateMachine/Character/CharacterStateMachineManager.h"
#include "UI/BattleUI.h"
#include "Misc/EnumClassFlags.h"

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
}

// Called when the game starts or when spawned
void AFightingCharacter::BeginPlay()
{
	Super::BeginPlay();
	
	// Initialize health
	if (HasAuthority())
	{
		Health = MaxHealth;
	}

	// Setup inputs
	if (APlayerController* PlayerController = Cast<APlayerController>(GetController()))
	{
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PlayerController->GetLocalPlayer()))
		{
			Subsystem->AddMappingContext(InputMappingContext, 0);
		}
	}

	// Spawn boxes
	if (HasAuthority())
	{
		BoxManager->Server_CreateBoxPools();
	}

	// Initialize Camera
	CachedCamera = GetWorld()->SpawnActor(Camera);

	// Initialize UI
	if (IsLocallyControlled() && PlayerUI)
	{
		BattleUI = CreateWidget<UBattleUI>(GetWorld(), PlayerUI);
		BattleUI->AddToViewport();
	}
}

// Called every frame
void AFightingCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	// Change physics profile when grounded/not grounded
	if (GetCharacterMovement() -> IsFalling())
	{
		GetCapsuleComponent() -> SetCollisionProfileName("Airborne");
	}
	else if (TimeSinceLastJumped > 0.5f)
	{
		GetCapsuleComponent() -> SetCollisionProfileName("Grounded");
	}

	// Movement logic
	HandleMovement();
	HandleRotation();
	UpdateDirToEnemy();
	TimeSinceLastJumped += DeltaTime;

	// Process Fixed Update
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
	HandleAttackMovement();
	HandleHitstopDuration();
}

void AFightingCharacter::HandleHitstopDuration()
{
	if (HitstopDuration > 0)
	{
		GetMesh()->GetAnimInstance()->Montage_Pause();
	}
	else
	{
		GetMesh()->GetAnimInstance()->Montage_Resume(nullptr);
	}
	
	if (HasAuthority() && HitstopDuration > 0)
	{
		--HitstopDuration;
		DEBUG_LOG(FString::SanitizeFloat(HitstopDuration))
	}
	
}

void AFightingCharacter::HandleAttackMovement()
{
	if ((AttackMoveElapsedTime / AttackMoveDuration) >= 1)
	{
		return;
	}
	
	float Alpha = FEasing::ApplyEasing(AttackMoveEasing, AttackMoveElapsedTime / AttackMoveDuration);
	FVector MoveDistance = UKismetMathLibrary::VLerp(FVector::Zero(), AttackMoveDesiredDistance, Alpha);
		
	MoveDistance -= AttackMoveDistanceTravelled;
	if (HasAuthority())
	{
		
		AttackMoveDistanceTravelled += MoveDistance;
		AttackMoveElapsedTime += GetWorld()->GetDeltaSeconds();
		FHitResult Hit;
		GetCharacterMovement()->SafeMoveUpdatedComponent(MoveDistance, GetActorRotation(), true, Hit);
	}
	else
	{
		Client_AddActorOffset(MoveDistance);
	}
}

void AFightingCharacter::ActivateAttackMovement(float Duration, FVector DesiredDistance,
	TEnumAsByte<EEasingFunc::Type> Easing)
{
	if (HasAuthority())
	{
		AttackMoveDuration = Duration;
		AttackMoveElapsedTime = 0;
		AttackMoveStartingLocation = GetActorLocation();
		AttackMoveDesiredDistance = DesiredDistance;
		AttackMoveDistanceTravelled = FVector::Zero();
	}
	else 
	{
		Server_SetAttackMoveDuration(Duration);
		Server_SetAttackMoveElapsedTime(0.f);
		Server_SetAttackMoveStartingLocation(GetActorLocation());
		Server_SetAttackMoveDesiredDistance(DesiredDistance);
		Server_SetAttackMoveDistanceTravelled(FVector::Zero());
	}
}

void AFightingCharacter::RegisterSuccessfulHit()
{
	StateMachineManager->SetCurrentTransitionStatesSetToIdle();
	bHitOpponent = true;
}

void AFightingCharacter::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);
	GetMesh()->bOnlyAllowAutonomousTickPose = false;
}

void AFightingCharacter::SetHitstunDuration(int32 StunFrames)
{
	if (HasAuthority())
	{
		HitstopDuration = StunFrames;
	}
	else
	{
		Server_SetHitstunDuration(StunFrames);
	}
}

void AFightingCharacter::Server_SetHitstunDuration_Implementation(int32 StunFrames)
{
	SetHitstunDuration(StunFrames);
}

void AFightingCharacter::Server_SetBlockState_Implementation(EBlockBoxType NewBlockState)
{
	this->BlockState = NewBlockState;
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

	if (IsLocallyControlled())
	{
		Server_SetJumpBool(CanJump);
		Server_SetCanRotate(CanRotate);
	}

	if (SwitchToIdle)
		StateMachineManager->SwitchToIdle();
	
	bHitOpponent = false;
}

void AFightingCharacter::Multicast_CancelAnimMontage_Implementation()
{
	StopAnimMontage();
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

void AFightingCharacter::InitiateJump(int Direction)
{
	TimeSinceLastJumped = 0;
	GetCapsuleComponent() -> SetCollisionProfileName("Airborne");
	FVector LaunchVelocity = CachedCamera->GetActorRightVector() * FMath::Sign(Direction) * JumpForwardForce;
	LaunchVelocity += FVector::UpVector * JumpVerticalForce;
	LaunchCharacter(LaunchVelocity, true, true);

	if (!HasAuthority())
	{
		Server_HandleJumpInput(Direction);
	}
}

void AFightingCharacter::InitiateDash(int Direction, float Duration)
{
	FVector DesiredDistance = CachedCamera->GetActorRightVector() * FMath::Sign(Direction) * DashDistance;

	// If no input, default to actor's forward dir
	if (Direction == 0)
	{
		DesiredDistance = DirToEnemy * DashDistance;
	}
	ActivateAttackMovement(Duration, DesiredDistance);
}

void AFightingCharacter::CancelAnimMontage()
{
	if (!HasAuthority())
	{
		Server_CancelAnimMontage();
	}
	else
	{
		Multicast_CancelAnimMontage();
	}
}

void AFightingCharacter::Server_CancelAnimMontage_Implementation()
{
	Multicast_CancelAnimMontage();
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
	DOREPLIFETIME(AFightingCharacter, bIsBlocking)
	DOREPLIFETIME(AFightingCharacter, Health)
	DOREPLIFETIME(AFightingCharacter, MaxHealth)
	DOREPLIFETIME(AFightingCharacter, BlockState)
	DOREPLIFETIME(AFightingCharacter, HitstopDuration)
}


void AFightingCharacter::HandleMovement()
{
	if (!IsLocallyControlled())
		return;
	
	if (InputManager->MoveAmount == 0 || !bCanMove)
		return;

	if (InputManager->LocalMovementDirection.Y < 0.0f)
		return;

	if (IsValid(GetWorld()))
	{
		const FVector CameraRight = UGameplayStatics::GetPlayerCameraManager(GetWorld(), 0)->GetActorRightVector();
		AddMovementInput(CameraRight, 1 * FMath::Sign(InputManager->RawMovementInput.X));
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

			if (GetCharacterMovement()->IsFalling())
			{
				return;
			}
			SetActorRotation(DirToEnemy.Rotation());
		}
	}
}

void AFightingCharacter::OnRep_SetHealth(float Value)
{
	// TODO: update UI
}

void AFightingCharacter::OnRep_SetMaxHealth(float Value)
{
	// TODO: update UI
}

void AFightingCharacter::Server_ApplyDamage_Implementation(float Damage)
{
	Health = FMath::Max(0, Health - Damage);
}

void AFightingCharacter::Server_Heal_Implementation(float HealAmount)
{
	Health = FMath::Min(Health + HealAmount, MaxHealth);
}

void AFightingCharacter::Knockup(float KnockUpForce)
{
	FVector LaunchVelocity = FVector::UpVector * KnockUpForce;
	LaunchCharacter(LaunchVelocity, false, true);

	if (HasAuthority() && !IsLocallyControlled())
	{
		Multicast_Knockup(KnockUpForce);
	}
}

void AFightingCharacter::Multicast_Knockup_Implementation(float KnockUpForce)
{
	FVector LaunchVelocity = FVector::UpVector * KnockUpForce;
	LaunchCharacter(LaunchVelocity, false, true);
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
			//StateMachineManager->Multicast_SwitchStateWithString(FName("FDA_Zura_StunLReco"));
			Multicast_CancelAnimMontage();
		}
		
	}
}

bool AFightingCharacter::CheckIfAttackBlocked(EHitBoxType HitBoxType)
{
	return (HitBoxType == EHitBoxType::EHBT_High && BlockState == EBlockBoxType::EBBT_High ||
		HitBoxType == EHitBoxType::EHBT_High && BlockState == EBlockBoxType::EBBT_Low ||
		HitBoxType == EHitBoxType::EHBT_Low && BlockState == EBlockBoxType::EBBT_Low ||
		HitBoxType == EHitBoxType::EHBT_Overhead && BlockState == EBlockBoxType::EBBT_High);
}

bool AFightingCharacter::HasSpecialAttributeTag(int32 FlagList, ESpecialAttributes SpecialAttribute)
{
	return (FlagList & static_cast<int32>(SpecialAttribute)) != 0;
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

float AFightingCharacter::GetHealth()
{
	return Health;
}

float AFightingCharacter::GetMaxHealth()
{
	return MaxHealth;
}

void AFightingCharacter::Server_SetCanRotate_Implementation(bool CanRotate)
{
	bCanRotate = CanRotate;
}

void AFightingCharacter::Server_HandleJumpInput_Implementation(int Direction)
{
	InitiateJump(Direction);
}

void AFightingCharacter::Server_SetMovementMode_Implementation(EMovementMode MovementMode)
{
	GetCharacterMovement()->SetMovementMode(MovementMode);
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
	bool AttackIsBlocked = CheckIfAttackBlocked(AttackAttributes.HitBoxType);

	// Handle Stun
	float ModifiedStunDuration = AttackIsBlocked ? AttackAttributes.AttributesAgainstBlocks.BlockStunDuration : AttackAttributes.AttributesAgainstGrounded.NormalStunDuration;
	if (ModifiedStunDuration > 0)
	{
		this->StunDuration = ModifiedStunDuration;

		if (!AttackIsBlocked && (AttackAttributes.HitBoxType == EHitBoxType::EHBT_Low))
		{
			StateMachineManager->PlayReactionState(EReactionState::ERS_StunL);
		}
		else if (!AttackIsBlocked && (AttackAttributes.HitBoxType == EHitBoxType::EHBT_High))
		{
			StateMachineManager->PlayReactionState(EReactionState::ERS_StunH);
		}
		else if (AttackIsBlocked && GetInputManager()->ClampedMovementDirection.Y < 0)
		{
			StateMachineManager->PlayReactionState(EReactionState::ERS_BlockFlinchCrouch);
		}
		else if (AttackIsBlocked)
		{
			StateMachineManager->PlayReactionState(EReactionState::ERS_BlockFlinchStanding);
		}
	}

	if (!AttackIsBlocked)
			DEBUG_LOG("ATTACK NOT BLOCKED")

	// Handle Knockback
	float ModifiedKnockbackDuration = AttackIsBlocked ? AttackAttributes.AttributesAgainstBlocks.BlockingKnockbackDuration : AttackAttributes.AttributesAgainstGrounded.NormalKnockbackDuration;
	float ModifiedKnockbackDistance =  AttackIsBlocked ? AttackAttributes.AttributesAgainstBlocks.BlockingKnockbackDistance : AttackAttributes.AttributesAgainstGrounded.NormalKnockbackDistance;
	FVector KnockBackDir = -DirToEnemy * ModifiedKnockbackDistance;
	ActivateAttackMovement(ModifiedKnockbackDuration, KnockBackDir);

	// Handle Damage
	if (HasSpecialAttributeTag(AttackAttributes.Attributes, ESpecialAttributes::ESA_Special) || !AttackIsBlocked)
	{
		Server_ApplyDamage(AttackAttributes.Damage);
	}
		

	// Handle Knockup
	if (AttackAttributes.AttributesAgainstGrounded.NormalKnockUp > 0)	
		Knockup(AttackAttributes.AttributesAgainstGrounded.NormalKnockUp);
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

