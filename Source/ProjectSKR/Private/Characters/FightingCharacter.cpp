// Fill out your copyright notice in the Description page of Project Settings.

#include "Characters/FightingCharacter.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "Blueprint/UserWidget.h"
#include "Camera/FightingGameCamera.h"
#include "Characters/CharacterActionManager.h"
#include "Characters/CharacterAudioManager.h"
#include "Characters/CharacterBoxManager.h"
#include "Characters/CharacterCombatManager.h"
#include "Characters/CharacterEffectsManager.h"
#include "Characters/CharacterInputManager.h"
#include "Components/BoxComponent.h"
#include "Game/GameState/FightingGameState.h"
#include "Kismet/GameplayStatics.h"
#include "Components/CapsuleComponent.h"
#include "Game/GameMode/FightingGameMode.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/KismetMathLibrary.h"
#include "Misc/Easing.h"
#include "Net/UnrealNetwork.h"
#include "ProjectSKR/DebugMacros.h"
#include "StateMachine/Character/CharacterStateMachineManager.h"
#include "UI/HUD/BattleUI.h"
#include "Misc/EnumClassFlags.h"
#include "UI/Menus/PauseMenu.h"
#include "UI/HUD/HealthBar.h"
#include "UI/CharacterSelect/CharacterChromaSelect.h"
#include "Engine/DataTable.h"





// Sets default values
AFightingCharacter::AFightingCharacter()
{
	PrimaryActorTick.bCanEverTick = true;
	InputManager = CreateDefaultSubobject<UCharacterInputManager>(FName("CharacterInputManager"));
	StateMachineManager = CreateDefaultSubobject<UCharacterStateMachineManager>(FName("StateMachine"));
	BoxManager = CreateDefaultSubobject<UCharacterBoxManager>(FName("BoxManager"));
	CombatManager = CreateDefaultSubobject<UCharacterCombatManager>(FName("CombatManager"));
	ActionManager = CreateDefaultSubobject<UCharacterActionManager>(FName("ActionManager"));
	EffectsManager = CreateDefaultSubobject<UCharacterEffectsManager>(FName("EffectsManager"));
	AudioManager = CreateDefaultSubobject<UCharacterAudioManager>(FName("AudioManager"));
	SetCanBeDamaged(true);

	
	PushBox = CreateDefaultSubobject<UBoxComponent>(FName("PushBox"));
	PushBox->SetCollisionProfileName(FName("PushBox"));
	PushBox->SetupAttachment(GetRootComponent());

	bIsPushBoxActive = true;

	SetReplicateMovement(true);
	
}

// Called when the game starts or when spawned
void AFightingCharacter::BeginPlay()
{
	Super::BeginPlay();

	if (AFightingGameState* GS = GetWorld()->GetGameState<AFightingGameState>())
	{
		CachedGameState = GS;
		CachedGameState->OnGameStateChange.AddDynamic(this, &AFightingCharacter::OnGamestateChanged);
	}
	
	if (CombatManager)
	{
		CombatManager->bHitOpponent = false;
	}
	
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

		// Initialize Camera
		if (GetWorld()->GetNetMode() == NM_Client || GetWorld()->GetNetMode() == NM_ListenServer)
		{
			CachedCamera = Cast<AFightingGameCamera>(GetWorld()->SpawnActor(Camera));
			PlayerController->SetViewTarget(CachedCamera);
		}
	}

	// Spawn boxes
	if (HasAuthority() && IsValid(BoxManager))
	{
		BoxManager->Server_CreateBoxPools();
	}
	
	if (IsLocallyControlled() && PlayerUI && (GetWorld()->GetNetMode() == NM_ListenServer || GetWorld()->GetNetMode() == NM_Client))
	{
		BattleUI = CreateWidget<UBattleUI>(GetWorld(), PlayerUI);
		BattleUI->AddToViewport();
		DEBUG_ERR("Spawned UI")
	}

	InitialGravityScale = GetCharacterMovement()->GravityScale;
	
	PushBox->OnComponentBeginOverlap.AddDynamic(this, &AFightingCharacter::EnablePushBoxBehavior);
	PushBox->OnComponentEndOverlap.AddDynamic(this, &AFightingCharacter::DisablePushBoxBehavior);

	OnCharacterLanded.AddDynamic(this, &AFightingCharacter::CancelAirAttackAnimation);
}


// Called every frame
void AFightingCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (!IsValid(CachedCamera))
	{
		CachedCamera = Cast<AFightingGameCamera>(UGameplayStatics::GetActorOfClass(GetWorld(), AFightingGameCamera::StaticClass()));
	}

	// Change physics profile when grounded/not grounded
	SetCollisionLayerBasedOnGroundedState();

	// Movement logic
	HandleMovement();
	HandleRotation();
	HandleTimeSinceLastGrounded();
	TimeSinceLastJumped += DeltaTime;
	
	while (FixedUpdateAccumulator >= FixedUpdateInterval)
	{
		FixedUpdate(DeltaTime);
		FixedUpdateAccumulator -= FixedUpdateInterval;
	}
	FixedUpdateAccumulator += DeltaTime;
	
}

void AFightingCharacter::SetCollisionLayerBasedOnGroundedState()
{
	if (GetCharacterMovement() -> IsFalling())
	{
		GetCapsuleComponent() -> SetCollisionProfileName("Airborne");
	}
	else if (TimeSinceLastJumped > 0.5f)
	{
		GetCapsuleComponent() -> SetCollisionProfileName("Grounded");
	}
}


void AFightingCharacter::Multicast_AddActorWorldRotation_Implementation(FRotator Rotation)
{
	AddActorWorldRotation(Rotation);
}

void AFightingCharacter::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);

	//GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Orange, FString::Printf(TEXT("Pawn name %s"), *NewController->GetPawn()->GetName()));
	
	GetMesh()->bOnlyAllowAutonomousTickPose = false;

	if (AFightingGameState* GameState = Cast<AFightingGameState>(GetWorld()->GetGameState<AFightingGameState>()))
	{
		CachedGameState = GameState;
		if (APlayerController* PlayerController = Cast<APlayerController>(NewController))
		{
			//GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Orange, FString::Printf(TEXT("Joining")));
			//GameState->JoinPlayer(PlayerController);
			PlayerController->ClientSetViewTarget(CachedCamera);
		}
	}

	// Setup inputs
	if (APlayerController* PlayerController = Cast<APlayerController>(GetController()))
	{
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PlayerController->GetLocalPlayer()))
		{
			//GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Orange, FString::Printf(TEXT("Setting Context")));
			Subsystem->AddMappingContext(InputMappingContext, 0);
		}
	}
	
}

void AFightingCharacter::HandleTimeSinceLastGrounded()
{
	if (!IsGrounded())
	{
		TimeSinceLastGrounded += GetWorld()->GetDeltaSeconds();
	}
	else if (TimeSinceLastGrounded > 0)
	{
		OnCharacterLanded.Broadcast();
		TimeSinceLastGrounded = 0;
	}
}

bool AFightingCharacter::IsGrounded()
{
	return GetMovementComponent()->IsMovingOnGround();
}

void AFightingCharacter::RotateTowardsEnemy()
{
	if (HasAuthority())
	{
		SetActorRotation(GetDirectionToEnemy().Rotation());
	}
	else
	{
		Server_RotateTowardsEnemy();
	}
}

void AFightingCharacter::Server_RotateTowardsEnemy_Implementation()
{
	RotateTowardsEnemy();
}

void AFightingCharacter::Server_LaunchCharacter_Implementation(FVector LaunchVelocity, bool OverrideXY, bool OverrideZ)
{
	Multicast_LaunchCharacter(LaunchVelocity, OverrideXY, OverrideZ);
}

void AFightingCharacter::PlayActionAnimation(UAnimMontage* Montage, bool IsPerformingAction, bool CanMove, bool CanJump, bool CanRotate)
{
	if (!IsValid(Montage))
	{
		DEBUG_ERR("Invalid Montage");
		return;
	}
	Server_PlayAnimMontage(Montage);
	CombatManager->bIsPerformingAction = IsPerformingAction;
	CombatManager->bCanMove = CanMove;
	Server_SetJumpBool(CanJump);
	Server_SetCanRotate(CanRotate);
}

void AFightingCharacter::ResetValues(bool IsPerformingAction, bool CanMove, bool CanJump, bool SwitchToIdle, bool CanRotate)
{
	CombatManager->bIsPerformingAction = IsPerformingAction;
	CombatManager->bCanMove = CanMove;

	if (IsLocallyControlled())
	{
		ActionManager->Server_ReleaseFromGrab();
		Server_SetJumpBool(CanJump);
		Server_SetCanRotate(CanRotate);
		ResetAttackMovementValues();
	}

	if (SwitchToIdle)
		StateMachineManager->SwitchToIdle();
	
	CombatManager->bHitOpponent = false;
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
		return;
	}
	
	if (IsValid(GetMesh()))
	{
		GetMesh()->GetAnimInstance()->RootMotionMode = ERootMotionMode::Type::NoRootMotionExtraction;
	}
	StopAnimMontage();
	GetMesh()->GetAnimInstance()->Montage_Play(Montage);
	
}

void AFightingCharacter::InitiateJump(int Direction)
{
	TimeSinceLastJumped = 0;
	GetCapsuleComponent() -> SetCollisionProfileName("Airborne");

	float DirectionAdjustment = 1;
	if (GetDirectionToEnemy().Dot(CachedCamera->GetActorRightVector()) < 0)
		DirectionAdjustment = -1;
	
    FVector LaunchVelocity = GetDirectionToEnemy() * DirectionAdjustment * FMath::Sign(Direction) * JumpForwardForce;
	LaunchVelocity += FVector::UpVector * JumpVerticalForce;
	LaunchCharacter(LaunchVelocity, true, true);

	if (!HasAuthority())
	{
		Server_HandleJumpInput(Direction);
	}
}

void AFightingCharacter::InitiateDash(int Direction, float Duration)
{
	float DirectionAdjustment = 1;
	if (GetDirectionToEnemy().Dot(CachedCamera->GetActorRightVector()) < 0)
		DirectionAdjustment = -1;
	
	FVector DesiredDistance = GetDirectionToEnemy() * DirectionAdjustment * FMath::Sign(Direction) * DashDistance;

	// If no input, default to actor's forward dir
	if (Direction == 0)
	{
		DesiredDistance = GetDirectionToEnemy() * DashDistance;
	}
	CombatManager->ActivateAttackMovement(DesiredDistance, true);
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

void AFightingCharacter::CancelAirAttackAnimation()
{
	if (HasAuthority() && BoxManager->AttachedHitBoxes.Num() > 0)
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

	PauseMenuWidget = CreateWidget<UPauseMenu>(GetWorld(), PauseMenuWidgetRef);
	PauseMenuWidget->PlayerCon = Cast<APlayerController>(GetController());
	PauseMenuWidget->OldPawn = PauseMenuWidget->PlayerCon->GetPawn();
	PauseMenuWidget->AddToViewport(2);
	PauseMenuWidget->SetVisibility(ESlateVisibility::Hidden);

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
	DOREPLIFETIME(AFightingCharacter, Health)
	DOREPLIFETIME(AFightingCharacter, MaxHealth)
	DOREPLIFETIME(AFightingCharacter, GravityEffectStartTime)
	DOREPLIFETIME(AFightingCharacter, GravityEffectDuration)
	DOREPLIFETIME(AFightingCharacter, bGravityEffectActive)
	DOREPLIFETIME(AFightingCharacter, bIsPushBoxActive)
}

void AFightingCharacter::SetChromaInfo(FCharacterChromaData ChromaData)
{
	USkeletalMeshComponent* MeshComp = GetMesh();
	FColor Empty = FColor(0, 0, 0, 0);

	
	for (FChromaData data : ChromaData.ChromaMaterials) {
			
		UMaterialInstanceDynamic* Material = MeshComp->CreateAndSetMaterialInstanceDynamic(data.MaterialIndex);
		if (data.MainColor != Empty) {
			Material->SetVectorParameterValue(TEXT("Albedo Tint"), data.MainColor);
		}
		if (data.EmissionColor != Empty) {
			Material->SetVectorParameterValue(TEXT("Emissive Tint"), data.EmissionColor);
		}
	}
	
}

bool AFightingCharacter::CanDamageCharacter(FAttackAttributes AttackAttributes)
{
	// TODO: Account for invincibility (not yet implemented)

	// Return false if OTG and not knocked down
	if ((CombatManager->bIsKnockedDown && CombatManager->HasSpecialAttributeTag(AttackAttributes.Attributes, ESpecialAttributes::ESA_OTG))
		|| !CombatManager->bIsKnockedDown)
	{
		return true;
	}

	return false;
}

void AFightingCharacter::Server_SetIsOverlapping_Implementation(bool active)
{
	bIsOverlapping = active;
}

void AFightingCharacter::Multicast_LaunchCharacter_Implementation(FVector LaunchVelocity, bool OverrideXY, bool OverrideZ)
{
	LaunchCharacter(LaunchVelocity, OverrideXY, OverrideZ);
}

FVector AFightingCharacter::GetCharacterCameraFacingDirection()
{
	const FVector CameraRight = CachedCamera->GetActorRightVector();
	return CameraRight.Dot(GetDirectionToEnemy()) < 0 ? -CameraRight : CameraRight;
}

float AFightingCharacter::GetDistanceToEnemy()
{
	return GetDistanceTo(Enemy);
}

void AFightingCharacter::HandlePushBoxCollision()
{
	if (bIsOverlapping && Enemy && HasAuthority() && bIsPushBoxActive)
	{
		AFightingCharacter* EnemyCharacter = Enemy;
		FVector FlatEnemyPosition = EnemyCharacter->GetActorLocation();
		FlatEnemyPosition.Z = 0;

		FVector FlatPlayerPosition = GetActorLocation();
		FlatPlayerPosition.Z = 0;

		float Distance = FVector::Dist(FlatEnemyPosition, FlatPlayerPosition);
		float CombinedExtent  = EnemyCharacter->PushBox->GetUnscaledBoxExtent().X + PushBox->GetUnscaledBoxExtent().X;
		float DistanceToCover = CombinedExtent - Distance;
		FVector DirectionToGo = -GetDirectionToEnemy();
		FVector TargetLocation  = GetActorLocation() + DirectionToGo * DistanceToCover;


		bool BothPlayersInAir = !Enemy->IsGrounded() && !IsGrounded();
		bool BothPlayersGrounded = Enemy->IsGrounded() && IsGrounded();
		bool BothMovingSameVerticalDirection = FMath::Sign(Enemy->GetVelocity().Z) == FMath::Sign(GetVelocity().Z);
		float InterpSpeed = 100.f;
		bool AnyPlayersAreAttackMoving = Enemy->CombatManager->bAttackMoveIsActive || CombatManager->bAttackMoveIsActive;
		bool AnyPlayersLaunched = Enemy->StateMachineManager->GetCurrentReactionState() == EReactionState::ERS_StunLaunch || StateMachineManager->GetCurrentReactionState() == EReactionState::ERS_StunLaunch;

		if (AnyPlayersAreAttackMoving && BothPlayersInAir)
		{
			InterpSpeed = 10000.f;
			if (GetDirectionToEnemy().Dot(CombatManager->CurrentAttackMoveVelocity) > 0)
			{
				CombatManager->StopAttackMovement();
			}
		}
		else if (AnyPlayersAreAttackMoving && BothPlayersGrounded)
		{
			InterpSpeed = 200.f;
			if (GetDirectionToEnemy().Dot(CombatManager->CurrentAttackMoveVelocity) > 0)
			{
				CombatManager->StopAttackMovement();
			}
		}
		else if (BothPlayersGrounded)
		{
			InterpSpeed = 100.f;
		}
		else if (BothPlayersInAir && BothMovingSameVerticalDirection && AnyPlayersLaunched)
		{
			InterpSpeed = 400.f;
		}
		else if (BothPlayersInAir && BothMovingSameVerticalDirection)
		{
			InterpSpeed = 5000.f;
		}
		else if (BothPlayersInAir && !BothMovingSameVerticalDirection)
		{
			InterpSpeed = 125.f;
		}
		
		FVector DesiredDistance = FMath::VInterpConstantTo( GetActorLocation(), TargetLocation, GetWorld()->GetDeltaSeconds(), InterpSpeed);
		FVector Delta = DesiredDistance - GetActorLocation();
		Delta.Z = 0;

		//if (!GetCombatManager()->bAttackMoveIsActive)
			Server_AddActorWorldOffset(Delta);
	}

#if WITH_EDITOR
	DrawDebugBox(
		GetWorld(),
		PushBox->GetComponentLocation(),
		PushBox->GetUnscaledBoxExtent(),
		PushBox->GetComponentQuat(),  
		FColor::Yellow);
#endif
	
}

FVector AFightingCharacter::GetDirectionToEnemy()
{
	return CachedGameState->GetDirectionToEnemy(this);
}


void AFightingCharacter::ChangeGravity(float GravityScale, bool StopCurrentVelocity)
{
	if (HasAuthority())
	{
		Multicast_ChangeGravity(GravityScale, StopCurrentVelocity);
	}
	else if (IsLocallyControlled())
	{
		// Local prediction
		GetCharacterMovement()->GravityScale = GravityScale;
		Server_ChangeGravity(GravityScale, StopCurrentVelocity);
	}
}

void AFightingCharacter::Server_StartGravityCurve_Implementation(FRuntimeFloatCurve NewCurve, float Duration, bool StopCurrentVelocity)
{
	CurrentGravityCurve = NewCurve;
	GravityEffectStartTime = GetWorld()->GetTimeSeconds();
	GravityEffectDuration = Duration;
	bGravityEffectActive = true;
	ChangeGravity(NewCurve.GetRichCurveConst()->Eval(0), StopCurrentVelocity);

	OnRep_GravityEffectChanged();
}

void AFightingCharacter::OnRep_GravityEffectChanged()
{
	if (!bGravityEffectActive)
	{
		GetCharacterMovement()->GravityScale = InitialGravityScale;
	}
}

void AFightingCharacter::EvaluateGravityCurve(float DeltaTime)
{
	if (!bGravityEffectActive || !HasAuthority()) return;

	// Get time elapsed 
	float ServerNow = GetWorld()->GetTimeSeconds();
	float ElapsedTime = ServerNow - GravityEffectStartTime;
	float Alpha = FMath::Clamp(ElapsedTime / GravityEffectDuration, 0.f, 1.f);

	float CurveValue  = CurrentGravityCurve.GetRichCurveConst()->Eval(Alpha);
	ChangeGravity(CurveValue, false);

	if (HasAuthority())
	{
		DEBUG_WARN(FString::SanitizeFloat(GetCharacterMovement()->GravityScale));
	}
	
	if (HasAuthority() && ElapsedTime >= GravityEffectDuration)
	{
		bGravityEffectActive = false;
		ChangeGravity(InitialGravityScale, false);
	}

	
}


void AFightingCharacter::ResetAttackMovementValues()
{
	CombatManager->bStopAttackMoveOnHit = false;
	CombatManager->Server_SetAttackMoveCancelled(false);;
	CombatManager->Server_SetAttackMoveIsActive(false);
	CombatManager->Server_SetCurrentAttackMoveVelocity(FVector::ZeroVector);
}

FVector AFightingCharacter::ClampDirToEnemy(FVector Direction)
{
	FVector Result = GetDirectionToEnemy();
	if (GetDirectionToEnemy().Dot(Direction) < 0)
	{
		Result = -GetDirectionToEnemy();
	}

	return Result;
}

void AFightingCharacter::Server_ForceCheckCollision_Implementation()
{
	HandlePushBoxCollision();
}

void AFightingCharacter::OnGamestateChanged(EGameState NewState)
{
	FInputModeGameOnly inputMode;
	switch (NewState)
	{
	case EGameState::Playing:
		CustomTimeDilation = 1;
		//InputManager->SetActive(true);
		//GEngine->AddOnScreenDebugMessage(-1, 7, FColor::Orange, FString::Printf(TEXT("Playing")));
		
		inputMode.SetConsumeCaptureMouseDown(false);
		if (APlayerController* con = Cast<APlayerController>(GetController())) {
			con->Possess(con->GetPawn());
			con->SetInputMode(inputMode);
		}
		break;
	case EGameState::Menu:
		CustomTimeDilation = 0;
		//StopAnimMontage();
		//Animation
		break;
	case EGameState::PreRound:
		CustomTimeDilation = 0;
		//StopAnimMontage();
		break;
	case EGameState::WaitingForConnection:
		CustomTimeDilation = 0;
		//StopAnimMontage();
		break;
	case EGameState::Paused:
		CustomTimeDilation = 0;
		//StopAnimMontage();
		//GEngine->AddOnScreenDebugMessage(-1, 7, FColor::Cyan, FString::Printf(TEXT("Paused")));
		//InputManager->SetActive(false);
		break;
	case EGameState::Super:
		break;
	case EGameState::EndRound:
		CustomTimeDilation = 0;
		//StopAnimMontage();
	default:
		break;
	}

}

void AFightingCharacter::Server_ActivatePushBoxCollisions_Implementation(bool Active)
{
	bIsPushBoxActive = Active;
}

void AFightingCharacter::Multicast_ChangeGravity_Implementation(float GravityScale, bool StopCurrentVelocity)
{
	if (StopCurrentVelocity)
	{
		GetCharacterMovement()->Velocity = FVector::ZeroVector;
	}
	
	GetCharacterMovement()->GravityScale = GravityScale;
}

void AFightingCharacter::Server_ChangeGravity_Implementation(float GravityScale, bool StopCurrentVelocity)
{
	Multicast_ChangeGravity(GravityScale, StopCurrentVelocity);

	if (StopCurrentVelocity)
	{
		GetCharacterMovement()->Velocity = FVector::ZeroVector;
	}
}

void AFightingCharacter::SetCameraTrackingActive(bool Active)
{
	if (!CachedCamera)
		return;

	if (IsLocallyControlled())
	{
		CachedCamera->bActive = Active;
	}
}

UDataTable* AFightingCharacter::GetChromaData()
{
	return ChromaDataTable;
}

void AFightingCharacter::HookupRest(FOnRoundReset& RoundResetDelegate, FTransform spawnPoint)
{
	RoundResetDelegate.AddDynamic(this, &AFightingCharacter::ResetRound);

	StartLocation = spawnPoint;
}

void AFightingCharacter::ResetRound()
{
	//SetActorLocation();
	CancelAnimMontage();
	SetActorTransform(StartLocation);

	if (CombatManager)
	{
		CombatManager->bHitOpponent = false;
	}

	// Initialize health
	if (HasAuthority())
	{
		Health = MaxHealth;
	}
	CustomTimeDilation = 1;
	InitialGravityScale = GetCharacterMovement()->GravityScale;
}

void AFightingCharacter::Client_SetCameraTrackingActive_Implementation(bool Active)
{
	SetCameraTrackingActive(Active);
}

void AFightingCharacter::HandleMovement()
{
	if (!IsLocallyControlled())
		return;
	
	if (InputManager->MoveAmount == 0 || !CombatManager->bCanMove)
		return;

	if (InputManager->LocalMovementDirection.Y < 0.0f)
		return;

	if (IsValid(GetWorld()) && Enemy && CachedCamera)
	{
		const FVector CameraRight = CachedCamera->GetActorRightVector();

		float CombinedExtent  = Enemy->PushBox->GetUnscaledBoxExtent().X + PushBox->GetUnscaledBoxExtent().X;
		FVector PlayerMovementDirection = CameraRight * FMath::Sign(InputManager->RawMovementInput.X);

		// if too close to enemy and both players are walking towards each other, stop movement
		if (GetDistanceToEnemy() <= CombinedExtent 
			&& (!Enemy->GetInputManager()->ClampedMovementDirection.IsNearlyZero() && !GetInputManager()->ClampedMovementDirection.IsNearlyZero())
			&& PlayerMovementDirection.Dot(GetDirectionToEnemy()) > 0)
			return;

		AddMovementInput(CameraRight, 1 * FMath::Sign(InputManager->RawMovementInput.X));
	}
}

void AFightingCharacter::HandleRotation()
{
	if (!CombatManager->bCanRotate)
		return;
	
	if (AFightingGameState* GameState = Cast<AFightingGameState>(GetWorld()->GetGameState<AFightingGameState>()))
	{
		if (IsValid(GameState->GetEnemyPlayer(this)))
		{
			Enemy = GameState->GetEnemyPlayer(this);

			if (GetCharacterMovement()->IsMovingOnGround() && CachedCamera)
			{
				const FVector CameraRight = CachedCamera->GetActorRightVector();
				SetActorRotation(GetDirectionToEnemy().Rotation());
			}
			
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

void AFightingCharacter::EnablePushBoxBehavior(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (!HasAuthority())
		return;
	
	
	if (AFightingCharacter* EnemyCharacter = Cast<AFightingCharacter>(OtherActor))
	{
		Server_SetIsOverlapping(true);
		OnPushBoxCollided.Broadcast();
	}
}

void AFightingCharacter::DisablePushBoxBehavior(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	if (!HasAuthority())
		return;
	
	if (AFightingCharacter* EnemyCharacter = Cast<AFightingCharacter>(OtherActor))
	{
		Server_SetIsOverlapping(false);
		bIsOverlapping = false;
	}
}

void AFightingCharacter::FixedUpdate(float DeltaTime)
{
	HandlePushBoxCollision();
	EvaluateGravityCurve(DeltaTime);
}

void AFightingCharacter::Multicast_OnDamageTaken_Implementation(float RemainingHealth, float DamageTaken)
{
	OnDamageTaken.Broadcast(this, RemainingHealth, DamageTaken);
}

void AFightingCharacter::Server_ApplyDamage_Implementation(float Damage)
{
	if (Health == 0)
		return;
	
	Health = FMath::Max(0, Health - Damage);
	

	if (Health <= 0) {
		Cast<AFightingGameState>(UGameplayStatics::GetGameState(GetWorld()))->HandleRematch();
	}
	Multicast_OnDamageTaken(Health, Damage);
}

void AFightingCharacter::Server_Heal_Implementation(float HealAmount)
{
	Health = FMath::Min(Health + HealAmount, MaxHealth);
}

void AFightingCharacter::Server_SetCanRotate_Implementation(bool CanRotate)
{
	CombatManager->bCanRotate = CanRotate;
}

void AFightingCharacter::Server_HandleJumpInput_Implementation(int Direction)
{
	InitiateJump(Direction);
}

void AFightingCharacter::Server_SetMovementMode_Implementation(EMovementMode MovementMode)
{
	GetCharacterMovement()->SetMovementMode(MovementMode);
}

void AFightingCharacter::Server_SetIsKnockedDown_Implementation(bool IsKnocked)
{
	CombatManager->bIsKnockedDown = IsKnocked;
}

void AFightingCharacter::Multicast_AddActorWorldOffset_Implementation(FVector Offset)
{
	AddActorWorldOffset(Offset, false);
}

void AFightingCharacter::Client_AddActorOffset_Implementation(const FVector& Delta)
{
	FHitResult Hit;
	GetCharacterMovement()->SafeMoveUpdatedComponent(Delta, GetActorRotation(), true, Hit);
}

void AFightingCharacter::Server_AddActorWorldOffset_Implementation(FVector Offset)
{
	Multicast_AddActorWorldOffset(Offset);
}

void AFightingCharacter::Server_SetJumpBool_Implementation(bool CanJump)
{
	CombatManager->bCanJump = CanJump;
}

