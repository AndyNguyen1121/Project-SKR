// Fill out your copyright notice in the Description page of Project Settings.


#include "Characters/CharacterCombatManager.h"
#include "UI/HUD/HealthBar.h"
#include "Boxes/HitBox.h"
#include "Characters/CharacterAudioManager.h"
#include "Characters/CharacterBoxManager.h"
#include "Characters/CharacterInputManager.h"
#include "Characters/FightingCharacter.h"
#include "Components/BoxComponent.h"
#include "DataAssets/FightingCharacterDataAsset.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Misc/Easing.h"
#include "Net/UnrealNetwork.h"
#include "ProjectSKR/DebugMacros.h"
#include "StateMachine/Character/CharacterStateMachineManager.h"


// Sets default values for this component's properties
UCharacterCombatManager::UCharacterCombatManager()
{
	PrimaryComponentTick.bCanEverTick = true;
	SetIsReplicatedByDefault(true);
}


// Called when the game starts
void UCharacterCombatManager::BeginPlay()
{
	Super::BeginPlay();
	if (AFightingCharacter* Character = Cast<AFightingCharacter>(GetOwner()))
	{
		FightingCharacterOwner = Character;
	}
	else
	{
		DEBUG_ERR("No fighting character found for CombatManager.")
	}
	
	if (IsValid(FightingCharacterOwner))
	{
		FightingCharacterOwner->OnCharacterLanded.AddDynamic(this, &UCharacterCombatManager::HandleKnockdownTransitions);
	}
}

void UCharacterCombatManager::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(UCharacterCombatManager, bCanJump)
	DOREPLIFETIME(UCharacterCombatManager, bCanRotate)
	DOREPLIFETIME(UCharacterCombatManager, bIsBlocking)
	DOREPLIFETIME(UCharacterCombatManager, BlockState)
	DOREPLIFETIME(UCharacterCombatManager, HitstopDuration)
	DOREPLIFETIME(UCharacterCombatManager, bIsKnockedDown)
	DOREPLIFETIME(UCharacterCombatManager, CurrentAttackMoveVelocity)
	DOREPLIFETIME(UCharacterCombatManager, bAttackMoveIsActive)
	DOREPLIFETIME(UCharacterCombatManager, bAttackMoveCancelled)
	DOREPLIFETIME(UCharacterCombatManager, ComboLimiter)
	DOREPLIFETIME(UCharacterCombatManager, ComboMeter)
	DOREPLIFETIME(UCharacterCombatManager, IFrames)
	DOREPLIFETIME(UCharacterCombatManager, CurrentStunDuration)
	DOREPLIFETIME(UCharacterCombatManager, AppliedStunDuration)
}


// Called every frame
void UCharacterCombatManager::TickComponent(float DeltaTime, ELevelTick TickType,
                                            FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);


	// ignores custom time dilation
	const float WorldDelta = GetWorld()->GetDeltaSeconds();
	HitstopAccumulator += WorldDelta;
	while (HitstopAccumulator >= FixedUpdateInterval)
	{
		HandleHitstopDuration();
		HitstopAccumulator -= FixedUpdateInterval;
	}

	// does not ignore custom time dilation
	while (FixedUpdateAccumulator >= FixedUpdateInterval)
	{
		FixedUpdate();
		FixedUpdateAccumulator -= FixedUpdateInterval;
	}
	FixedUpdateAccumulator += DeltaTime;
	
	
}

void UCharacterCombatManager::FixedUpdate()
{
	ResolveAttackMovementCollision();
	HandleStunDuration();
	HandleInvincibiltyFrames();
}

void UCharacterCombatManager::Knockup(float KnockUpForce)
{
	FightingCharacterOwner->GetCharacterMovement()->SetMovementMode(MOVE_Falling);
	if (FightingCharacterOwner->HasAuthority())
	{
		FightingCharacterOwner->GetCharacterMovement()->Velocity.Z = KnockUpForce;
	}
}

void UCharacterCombatManager::Multicast_Knockup_Implementation(float KnockUpForce)
{
	FightingCharacterOwner->GetCharacterMovement()->Velocity.Z = KnockUpForce;
}

void UCharacterCombatManager::HandleStunDuration()
{
	if (HitstopDuration > 0)
		return;
	OnStunDurationChanged.Broadcast(CurrentStunDuration, AppliedStunDuration);
	if (CurrentStunDuration <= 0)
		return;
		
	if (!FightingCharacterOwner->HasAuthority())
		return;
	
	--CurrentStunDuration;

	UCharacterStateMachineManager* StateMachine = FightingCharacterOwner->GetStateMachineManager();

	if (RecoveryAnimFrames >= CurrentStunDuration)
	{
		if (StateMachine->GetCurrentReactionState() == EReactionState::ERS_KnockDown)
		{
			StateMachine->PlayReactionState(EReactionState::ERS_KnockDownReco);
		}
		else
		{
			FightingCharacterOwner->Multicast_CancelAnimMontage();
			StateMachine->SetReactionStateToNone();
		}
	}

	// if in grounded stun and now in air, switch to air stun
	if (!FightingCharacterOwner->IsGrounded())
	{
		if (StateMachine->GetCurrentReactionState() == EReactionState::ERS_StunH)
		{
			StateMachine->PlayReactionState(EReactionState::ERS_AirStunH);
		}
		else if (StateMachine->GetCurrentReactionState() == EReactionState::ERS_StunL)
		{
			StateMachine->PlayReactionState(EReactionState::ERS_AirStunL);
		}
		else if (StateMachine->GetCurrentReactionState() == EReactionState::ERS_StunOH)
		{
			StateMachine->PlayReactionState(EReactionState::ERS_AirStunH);
		}
	}
	
	if (CurrentStunDuration == 0) {

		// calls event on both clients
		Multicast_OnDamageStopped();
		ResetComboMeter();
	}
	
}

void UCharacterCombatManager::HandleInvincibiltyFrames()
{
	if (!FightingCharacterOwner->HasAuthority())
		return;

	if (HitstopDuration > 0)
		return;
	
	if (IFrames > 0)
	{
		--IFrames;

		if (IFrames <= 0)
		{
			FightingCharacterOwner->GetBoxManager()->Server_SetAllHurtBoxesActive(true);
		}
	}

}

bool UCharacterCombatManager::CheckIfAttackBlocked(const FAttackAttributes& AttackAttributes)
{
	if (HasSpecialAttributeTag(AttackAttributes.Attributes, ESpecialAttributes::ESA_Overhead) && BlockState != EBlockBoxType::EBBT_High)
	{
		return false;
	}

	// always check special attributes first
	return (HasSpecialAttributeTag(AttackAttributes.Attributes, ESpecialAttributes::ESA_Overhead) && BlockState == EBlockBoxType::EBBT_Low ||
	AttackAttributes.HitBoxType == EHitBoxType::EHBT_High && BlockState == EBlockBoxType::EBBT_High ||
	AttackAttributes.HitBoxType == EHitBoxType::EHBT_High && BlockState == EBlockBoxType::EBBT_Low ||
	AttackAttributes.HitBoxType == EHitBoxType::EHBT_Low && BlockState == EBlockBoxType::EBBT_Low);
}

bool UCharacterCombatManager::HasSpecialAttributeTag(int32 FlagList, ESpecialAttributes SpecialAttribute)
{
	return (FlagList & static_cast<int32>(SpecialAttribute)) != 0;
}

void UCharacterCombatManager::HandleHitstopDuration()
{
	if (HitstopDuration > 0)
	{
		
		FightingCharacterOwner->CustomTimeDilation = 0;
	}
	else
	{
		FightingCharacterOwner->CustomTimeDilation = 1;
	}
	
	if (HitstopDuration > 0)
	{
		--HitstopDuration;

		if (HitstopDuration == 0)
		{
			FightingCharacterOwner->ChangeGravity(FightingCharacterOwner->InitialGravityScale, false);
		}
	}
	
}

void UCharacterCombatManager::HandleKnockdownTransitions()
{
	UCharacterStateMachineManager* StateMachine = FightingCharacterOwner->GetStateMachineManager();
	
	// if stunned in air, knockdown
	if (StateMachine->GetCurrentReactionState() == EReactionState::ERS_AirStunH || 
		StateMachine->GetCurrentReactionState() == EReactionState::ERS_AirStunL ||
		(StateMachine->GetCurrentReactionState() == EReactionState::ERS_StunLaunch && FightingCharacterOwner->TimeSinceLastGrounded > 0.15f))
	{
		StateMachine->PlayReactionState(EReactionState::ERS_KnockDown);
	}
}

void UCharacterCombatManager::AddToComboMeter(int ComboAddition, int ComboStarter)
{
	if (ComboLimiter == 0)
	{
		ComboLimiter = ComboStarter;
	}
	
	ComboMeter += ComboAddition;
	DEBUG_ERR(FString::SanitizeFloat(ComboMeter))
	DEBUG_ERR(FString::SanitizeFloat(ComboLimiter))
	if (ComboMeter >= ComboLimiter)
	{
		ResetComboMeter();
		Server_SetInvincibilityFrames(15 + CurrentStunDuration);
	}
	else
	{
		Multicast_UpdateComboMeter(ComboMeter / ComboLimiter);
	}
	
}

void UCharacterCombatManager::ResetComboMeter()
{
	ComboLimiter = 0;
	ComboMeter = 0;
	Multicast_UpdateComboMeter(-1);
}

void UCharacterCombatManager::Multicast_OnStunDurationChanged_Implementation()
{
	OnStunDurationChanged.Broadcast(CurrentStunDuration, AppliedStunDuration);
}

void UCharacterCombatManager::Multicast_OnUpdateComboCount_Implementation()
{
	OnUpdateComboCount.ExecuteIfBound();
}

bool UCharacterCombatManager::ResolveAttackMovementCollision()
{
	if (!IsValid(FightingCharacterOwner) || !bAttackMoveIsActive || !FightingCharacterOwner->HasAuthority() || bAttackMoveCancelled || CurrentAttackMoveVelocity.Size() < 5000)
		return false;

	DEBUG_ERR("Resolving")

	FVector CurrentLocation = FightingCharacterOwner->GetActorLocation();
	FVector Velocity = FightingCharacterOwner->GetCharacterMovement()->Velocity;
	FVector NextLocation = CurrentLocation + (CurrentAttackMoveVelocity * GetWorld()->GetDeltaSeconds() * 0.6f);

	// Sweep from current to next position looking for push boxes
	FHitResult Hit;
	FCollisionShape BoxShape = FCollisionShape::MakeBox(FightingCharacterOwner->PushBox->GetUnscaledBoxExtent());

	FCollisionQueryParams Params;
	Params.AddIgnoredActor(FightingCharacterOwner);
	Params.AddIgnoredComponent(FightingCharacterOwner->PushBox);

	if (Velocity.GetSafeNormal().Dot(FightingCharacterOwner->GetDirectionToEnemy()) < 0)
	{
		FVector Offset = -FightingCharacterOwner->GetDirectionToEnemy() * FightingCharacterOwner->PushBox->GetUnscaledBoxExtent().X * 2.f;
		CurrentLocation += Offset;
		NextLocation += Offset;
	}

	bool bHit = GetWorld()->SweepSingleByChannel(
	Hit,
	CurrentLocation,
	NextLocation,
	FightingCharacterOwner->GetActorQuat(),
	ECC_GameTraceChannel7,
	BoxShape,
	Params);

#if WITH_EDITOR

	DrawDebugBox(
	  GetWorld(),
	  CurrentLocation,
	  BoxShape.GetExtent(),
	  FightingCharacterOwner->GetActorQuat(),
	  FColor::Blue,  
	  false, -1.f, 0, 2.f);

	DrawDebugBox(
		GetWorld(),
		NextLocation,
		BoxShape.GetExtent(),
		FightingCharacterOwner->GetActorQuat(),
		Hit.bBlockingHit ? FColor::Red : FColor::Green,  
		false, -1.f, 0, 2.f);

	DrawDebugLine(
		GetWorld(),
		CurrentLocation,
		NextLocation,
		FColor::Yellow,
		false, -1.f, 0, 1.f);
#endif

	if (bHit)
	{
#if WITH_EDITOR
		DrawDebugBox(
		   GetWorld(),
		   Hit.ImpactPoint,
		   FVector(10.f, 10.f, 10.f),
		   FightingCharacterOwner->GetActorQuat(),
		   FColor::Orange,
		   false, 2.f, 0, 3.f);
#endif
		
		
		StopAttackMovement();
		FVector Location = Hit.ImpactPoint;
		Location.Z = FightingCharacterOwner->GetActorLocation().Z;
		float Magnitude = (Location - FightingCharacterOwner->GetActorLocation()).Size();
		FVector Direction = (Location - FightingCharacterOwner->GetActorLocation()).GetSafeNormal();
		
		if (Direction.Dot(FightingCharacterOwner->GetDirectionToEnemy()) > 0)
		{
			Direction = FightingCharacterOwner->GetDirectionToEnemy();
		}
		else
		{
			Direction = -FightingCharacterOwner->GetDirectionToEnemy();
		}

		DEBUG_ERR(Hit.GetActor()->GetName());
		FightingCharacterOwner->Server_AddActorWorldOffset(FightingCharacterOwner->GetDirectionToEnemy() * Magnitude);
		Server_SetAttackMoveCancelled(true);;
		DEBUG_LOG("Crash")
	}
	return true;
}

void UCharacterCombatManager::Server_SetInvincibilityFrames_Implementation(int32 Frames)
{
	if (Frames <= 0)
	{
		IFrames = 0;
		return;
	}

	IFrames = Frames;
	FightingCharacterOwner->BoxManager->Server_SetAllHurtBoxesActive(false);
}


void UCharacterCombatManager::Server_SetCurrentAttackMoveVelocity_Implementation(FVector Velocity)
{
	CurrentAttackMoveVelocity = Velocity;
}

void UCharacterCombatManager::Server_SetAttackMoveCancelled_Implementation(bool Active)
{
	bAttackMoveCancelled = Active;
}

void UCharacterCombatManager::Server_SetAttackMoveIsActive_Implementation(bool Active)
{
	bAttackMoveIsActive = Active;
}

void UCharacterCombatManager::Multicast_OnDamageStopped_Implementation()
{
	OnDamageStopped.Broadcast(FightingCharacterOwner);
}

void UCharacterCombatManager::Server_UpdateComboCounter_Implementation(float Value)
{
	Multicast_UpdateComboMeter(Value);
}

void UCharacterCombatManager::Multicast_UpdateComboMeter_Implementation(float Value)
{
	OnUpdateComboMeter.ExecuteIfBound(Value);
}

void UCharacterCombatManager::StopAttackMovement()
{
	Server_StopMovement();

	if (!FightingCharacterOwner->HasAuthority())
	{
		FVector CachedVelocity = FightingCharacterOwner->GetCharacterMovement()->Velocity;
		FightingCharacterOwner->GetCharacterMovement()->Velocity = FVector(0,0, CachedVelocity.Z);
	}
}

void UCharacterCombatManager::Server_StopMovement_Implementation()
{
	FVector CachedVelocity = FightingCharacterOwner->GetCharacterMovement()->Velocity;
	FightingCharacterOwner->GetCharacterMovement()->Velocity = FVector(0,0, CachedVelocity.Z);
	bAttackMoveIsActive = false;
	bAttackMoveCancelled = true;
}


void UCharacterCombatManager::ProcessAttackAttributes(const FAttackAttributes& AttackAttributes, AActor* EnemyActor, int32 HitStopFrames, FVector AttackVelocity)
{
	Server_ProcessAttackAttributes(AttackAttributes, EnemyActor, HitStopFrames, AttackVelocity);
}

void UCharacterCombatManager::Server_ProcessAttackAttributes_Implementation(FAttackAttributes AttackAttributes,
                                                                            AActor* EnemyActor, int32 HitStunFrames, FVector AttackVelocity)
{
	StopAttackMovement();
	// ORDER MATTERS....LIKE A LOT
	// Grounded, aerial, block reactions must be applied before the character gets knocked up
	ProcessStun(AttackAttributes, AttackVelocity);
	ProcessKnockback(AttackAttributes, AttackVelocity);
	ProcessKnockup(AttackAttributes);
	ProcessDamage(AttackAttributes);
	AddToComboMeter(AttackAttributes.ComboAddition, AttackAttributes.ComboStarter);
	SetHitstopDuration(HitStunFrames);
	
	
}

void UCharacterCombatManager::ActivateAttackMovement(const FVector& Distance, bool OverrideVelocity)
{
	FVector CharacterVelocity = FightingCharacterOwner->GetMovementComponent()->Velocity;
	FVector DesiredDistance = FVector(Distance.X + CharacterVelocity.X, Distance.Y + CharacterVelocity.Y, Distance.Z + CharacterVelocity.Z);
	
	if (FightingCharacterOwner->HasAuthority())
	{
		//Multicast_ActivateAttackMovement(Distance, OverrideVelocity);
		
		if (OverrideVelocity)
		{
			FightingCharacterOwner->GetMovementComponent()->Velocity = FVector::ZeroVector;
		}
		CurrentAttackMoveVelocity = DesiredDistance;
		FightingCharacterOwner->GetMovementComponent()->Velocity = DesiredDistance;
	}
	else
	{
		//Server_SetCurrentAttackMoveVelocity(DesiredDistance);
		//CurrentAttackMoveVelocity = DesiredDistance;
		Server_ActivateAttackMovement(Distance, OverrideVelocity);
	}
}

void UCharacterCombatManager::Multicast_ActivateAttackMovement_Implementation(const FVector& Distance, bool OverrideVelocity)
{
	FVector CharacterVelocity = FightingCharacterOwner->GetMovementComponent()->Velocity;
	if (OverrideVelocity)
	{
		FightingCharacterOwner->GetMovementComponent()->Velocity = FVector::ZeroVector;
	}
	FightingCharacterOwner->GetMovementComponent()->Velocity = FVector(Distance.X + CharacterVelocity.X, Distance.Y + CharacterVelocity.Y, Distance.Z + CharacterVelocity.Z);
}

void UCharacterCombatManager::Server_ActivateAttackMovement_Implementation(const FVector& Distance, bool OverrideVelocity)
{
	ActivateAttackMovement(Distance, OverrideVelocity);
}

void UCharacterCombatManager::ProcessKnockback(const FAttackAttributes& AttackAttributes, FVector AttackVelocity)
{
	bool AttackIsBlocked = CheckIfAttackBlocked(AttackAttributes);
	float FinalKnockbackDistance;
	
	if (FightingCharacterOwner->IsGrounded())
	{
		// Modify block knockback if the player is blocking
		FinalKnockbackDistance =  AttackIsBlocked ? AttackAttributes.AttributesAgainstBlocks.BlockingKnockbackDistance : AttackAttributes.AttributesAgainstGrounded.NormalKnockbackDistance;
	}
	else
	{
		FinalKnockbackDistance = AttackAttributes.AttributesAgainstAerials.AerialKnockbackDistance;
	}
	
	FVector KnockBackDir = FightingCharacterOwner->ClampDirToEnemy(AttackVelocity) * FinalKnockbackDistance;
	ActivateAttackMovement(KnockBackDir, true);
}

void UCharacterCombatManager::ProcessKnockBack(float Distance)
{
	FVector KnockBackDistance = FightingCharacterOwner->ClampDirToEnemy(-FightingCharacterOwner->GetActorForwardVector()) * Distance;
	ActivateAttackMovement(KnockBackDistance, true);
}

void UCharacterCombatManager::ProcessKnockup(const FAttackAttributes& AttackAttributes)
{
	bool AttackIsBlocked = CheckIfAttackBlocked(AttackAttributes);
	float FinalKnockupForce;
	
	if (FightingCharacterOwner->IsGrounded())
	{
		FinalKnockupForce = AttackIsBlocked ? AttackAttributes.AttributesAgainstBlocks.BlockKnockUp : AttackAttributes.AttributesAgainstGrounded.NormalKnockUp;
	}
	else
	{
		FinalKnockupForce = AttackAttributes.AttributesAgainstAerials.AerialKnockUp;
	}

	if (FinalKnockupForce > 0)	
		Knockup(FinalKnockupForce);
}

void UCharacterCombatManager::ProcessKnockup(float Distance)
{
	if (Distance > 0)	
		Knockup(Distance);
}

void UCharacterCombatManager::ProcessStun(const FAttackAttributes& AttackAttributes, FVector AttackVelocity)
{
	bool AttackIsBlocked = CheckIfAttackBlocked(AttackAttributes);
	
	float ModifiedStunDuration;

	if (!FightingCharacterOwner->IsGrounded())
	{
		ModifiedStunDuration = AttackAttributes.AttributesAgainstAerials.AerialStunDuration;
	}
	else
	{
		ModifiedStunDuration = AttackIsBlocked ? AttackAttributes.AttributesAgainstBlocks.BlockStunDuration : AttackAttributes.AttributesAgainstGrounded.NormalStunDuration;
	}
	
	if (ModifiedStunDuration > 0)
	{
		this->CurrentStunDuration = ModifiedStunDuration;
		AppliedStunDuration = ModifiedStunDuration;
		Multicast_OnStunDurationChanged();

		if (!AttackIsBlocked && HasSpecialAttributeTag(AttackAttributes.Attributes, ESpecialAttributes::ESA_Launcher))
		{
			FightingCharacterOwner->GetStateMachineManager()->PlayReactionState(EReactionState::ERS_StunLaunch);
		}
		else if (FightingCharacterOwner->IsGrounded())
		{
			if (!AttackIsBlocked && HasSpecialAttributeTag(AttackAttributes.Attributes, ESpecialAttributes::ESA_Overhead))
			{
				FightingCharacterOwner->GetStateMachineManager()->PlayReactionState(EReactionState::ERS_StunOH);
			}
			else if (!AttackIsBlocked && (AttackAttributes.HitBoxType == EHitBoxType::EHBT_Low))
			{
				FightingCharacterOwner->GetStateMachineManager()->PlayReactionState(EReactionState::ERS_StunL);
			}
			else if (!AttackIsBlocked && (AttackAttributes.HitBoxType == EHitBoxType::EHBT_High))
			{
				FightingCharacterOwner->GetStateMachineManager()->PlayReactionState(EReactionState::ERS_StunH);
			}
			else if (AttackIsBlocked && FightingCharacterOwner->GetInputManager()->ClampedMovementDirection.Y < 0)
			{
				FightingCharacterOwner->GetStateMachineManager()->PlayReactionState(EReactionState::ERS_BlockFlinchCrouch);
			}
			else if (AttackIsBlocked)
			{
				FightingCharacterOwner->GetStateMachineManager()->PlayReactionState(EReactionState::ERS_BlockFlinchStanding);
			}
		}
		else
		{
			if (!AttackIsBlocked && (AttackAttributes.HitBoxType == EHitBoxType::EHBT_Low))
			{
				FightingCharacterOwner->GetStateMachineManager()->PlayReactionState(EReactionState::ERS_AirStunL);
			}
			else if (!AttackIsBlocked && (AttackAttributes.HitBoxType == EHitBoxType::EHBT_High))
			{
				FightingCharacterOwner->GetStateMachineManager()->PlayReactionState(EReactionState::ERS_AirStunH);
			}
		}
	}
	FVector KnockBackDir = -FightingCharacterOwner->ClampDirToEnemy(AttackVelocity);
	FightingCharacterOwner->SetActorRotation(KnockBackDir.Rotation(), ETeleportType::None);
	FightingCharacterOwner->ChangeGravity(FightingCharacterOwner->InitialGravityScale, false);
}

void UCharacterCombatManager::ProcessStun(int32 StunFrames)
{
	CurrentStunDuration = StunFrames;
	AppliedStunDuration = StunFrames;
}

void UCharacterCombatManager::ProcessDamage(const FAttackAttributes& AttackAttributes)
{
	bool AttackIsBlocked = CheckIfAttackBlocked(AttackAttributes);

	if (HasSpecialAttributeTag(AttackAttributes.Attributes, ESpecialAttributes::ESA_Overhead) && BlockState == EBlockBoxType::EBBT_High)
	{
		DEBUG_ERR("Blocked")
	}
	
	if (HasSpecialAttributeTag(AttackAttributes.Attributes, ESpecialAttributes::ESA_Special) || !AttackIsBlocked)
	{
		FightingCharacterOwner->Server_ApplyDamage(AttackAttributes.Damage);
	}

	if (AttackIsBlocked)
	{
		FightingCharacterOwner->GetAudioManager()->Multicast_PlayBlockSFX(AttackAttributes.HitBoxType);
	}
	
	if (!AttackIsBlocked)
	{
		Multicast_OnUpdateComboCount();
	}
	FightingCharacterOwner->bGravityEffectActive = false;
}

void UCharacterCombatManager::ProcessDamage(float Damage)
{
	FightingCharacterOwner->Server_ApplyDamage(Damage);
	FightingCharacterOwner->GetAudioManager()->Multicast_PlayBlockSFX(EHitBoxType::EHBT_High);
	Multicast_OnUpdateComboCount();
}

void UCharacterCombatManager::Server_DealDamageRawToEnemy_Implementation(float Damage, EReactionState HitReaction,
	float KnockupDistance, float KnockbackDistance, int32 StunFrames)
{
	FightingCharacterOwner->GetEnemy()->GetCombatManager()->Server_DealDamageRaw(Damage, HitReaction, KnockupDistance, KnockbackDistance, StunFrames);
}

void UCharacterCombatManager::Server_DealDamageRaw_Implementation(float Damage, EReactionState HitReaction,
                                                                  float KnockupDistance, float KnockbackDistance, int32 StunFrames)
{
	ProcessKnockBack(KnockbackDistance);
	ProcessKnockup(KnockbackDistance);
	FightingCharacterOwner->GetStateMachineManager()->PlayReactionState(HitReaction);
	ProcessDamage(Damage);
	ProcessStun(StunFrames);
}

void UCharacterCombatManager::RegisterSuccessfulHit(EHitBoxType HitBoxType, bool PlaySFX)
{
	if (bStopAttackMoveOnHit)
	{
		StopAttackMovement();
		Server_SetAttackMoveCancelled(true);;
		DEBUG_LOG("Stop Movement")
	}

	if (PlaySFX)
		FightingCharacterOwner->GetAudioManager()->Server_PlayHitSFX(HitBoxType);
	
	bHitOpponent = true;
	FightingCharacterOwner->GetStateMachineManager()->SetCurrentTransitionStatesSetToIdle();
}

void UCharacterCombatManager::Server_SetBlockState_Implementation(EBlockBoxType NewBlockState)
{
	this->BlockState = NewBlockState;
}

void UCharacterCombatManager::SetHitstopDuration(int32 HitStopFrames)
{
	if (HitStopFrames < 1)
		return;
	
	if (FightingCharacterOwner->HasAuthority())
	{
		HitstopDuration = HitStopFrames;
	}
	else
	{
		Server_SetHitstopDuration(HitStopFrames);
	}
}

void UCharacterCombatManager::Server_SetHitstopDuration_Implementation(int32 StunFrames)
{
	SetHitstopDuration(StunFrames);
}



