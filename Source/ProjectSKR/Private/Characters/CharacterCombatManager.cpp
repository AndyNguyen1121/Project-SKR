// Fill out your copyright notice in the Description page of Project Settings.


#include "Characters/CharacterCombatManager.h"

#include "Boxes/HitBox.h"
#include "Characters/CharacterBoxManager.h"
#include "Characters/CharacterInputManager.h"
#include "Characters/FightingCharacter.h"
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

	if (AFightingCharacter* Character = Cast<AFightingCharacter>(GetOwner()))
	{
		FightingCharacterOwner = Character;
	}
	else
	{
		DEBUG_ERR("No fighting character found for CombatManager.")
	}
}


// Called when the game starts
void UCharacterCombatManager::BeginPlay()
{
	Super::BeginPlay();
}

void UCharacterCombatManager::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(UCharacterCombatManager, bCanJump)
	DOREPLIFETIME(UCharacterCombatManager, AttackMoveElapsedTime)
	DOREPLIFETIME(UCharacterCombatManager, AttackMoveDuration)
	DOREPLIFETIME(UCharacterCombatManager, AttackMoveDesiredDistance)
	DOREPLIFETIME(UCharacterCombatManager, AttackMoveDistanceTravelled)
	DOREPLIFETIME(UCharacterCombatManager, AttackMoveStartingLocation)
	DOREPLIFETIME(UCharacterCombatManager, bCanRotate)
	DOREPLIFETIME(UCharacterCombatManager, bIsBlocking)
	DOREPLIFETIME(UCharacterCombatManager, BlockState)
	DOREPLIFETIME(UCharacterCombatManager, HitstopDuration)
}


// Called every frame
void UCharacterCombatManager::TickComponent(float DeltaTime, ELevelTick TickType,
                                            FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	while (FixedUpdateAccumulator >= FixedUpdateInterval)
	{
		FixedUpdate();
		FixedUpdateAccumulator -= FixedUpdateInterval;
	}
	FixedUpdateAccumulator += DeltaTime;
}

void UCharacterCombatManager::FixedUpdate()
{
	HandleStunDuration();
	HandleAttackMovement();
	HandleHitstopDuration();
}

void UCharacterCombatManager::Knockup(float KnockUpForce)
{
	FVector LaunchVelocity = FVector::UpVector * KnockUpForce;
	FightingCharacterOwner->LaunchCharacter(LaunchVelocity, false, true);

	if (FightingCharacterOwner->HasAuthority() && !FightingCharacterOwner->IsLocallyControlled())
	{
		Multicast_Knockup(KnockUpForce);
	}
}

void UCharacterCombatManager::Multicast_Knockup_Implementation(float KnockUpForce)
{
	FVector LaunchVelocity = FVector::UpVector * KnockUpForce;
	FightingCharacterOwner->LaunchCharacter(LaunchVelocity, false, true);
}

void UCharacterCombatManager::HandleStunDuration()
{
	if (!FightingCharacterOwner->HasAuthority())
		return;
	
	if (StunDuration > 0)
	{
		--StunDuration;

		UCharacterStateMachineManager* StateMachine = FightingCharacterOwner->GetStateMachineManager();
		
		// if stunned in air, knockdown
		if ((StateMachine->GetCurrentReactionState() == EReactionState::ERS_AirStunH || 
			StateMachine->GetCurrentReactionState() == EReactionState::ERS_AirStunL)
			&& FightingCharacterOwner->IsGrounded())
		{
			StateMachine->PlayReactionState(EReactionState::ERS_KnockDown);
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

		if (RecoveryAnimFrames == StunDuration)
		{
			if (FightingCharacterOwner->StateMachineManager->GetCurrentReactionState() == EReactionState::ERS_KnockDown)
			{
				FightingCharacterOwner->StateMachineManager->PlayReactionState(EReactionState::ERS_KnockDownReco);
			}
			else
			{
				FightingCharacterOwner->Multicast_CancelAnimMontage();
			}
		}
		
	}
}

bool UCharacterCombatManager::CheckIfAttackBlocked(const FAttackAttributes& AttackAttributes)
{
	return (AttackAttributes.HitBoxType == EHitBoxType::EHBT_High && BlockState == EBlockBoxType::EBBT_High ||
	AttackAttributes.HitBoxType == EHitBoxType::EHBT_High && BlockState == EBlockBoxType::EBBT_Low ||
	AttackAttributes.HitBoxType == EHitBoxType::EHBT_Low && BlockState == EBlockBoxType::EBBT_Low ||
	HasSpecialAttributeTag(AttackAttributes.Attributes, ESpecialAttributes::ESA_Overhead) && BlockState == EBlockBoxType::EBBT_High);
}

bool UCharacterCombatManager::HasSpecialAttributeTag(int32 FlagList, ESpecialAttributes SpecialAttribute)
{
	return (FlagList & static_cast<int32>(SpecialAttribute)) != 0;
}

void UCharacterCombatManager::HandleHitstopDuration()
{
	if (HitstopDuration > 0)
	{
		FightingCharacterOwner->GetMesh()->GetAnimInstance()->Montage_Pause();
	}
	else
	{
		FightingCharacterOwner->GetMesh()->GetAnimInstance()->Montage_Resume(nullptr);
	}
	
	if (FightingCharacterOwner->HasAuthority() && HitstopDuration > 0)
	{
		--HitstopDuration;
	}
}


void UCharacterCombatManager::ProcessAttackAttributes(const FAttackAttributes& AttackAttributes, AActor* EnemyActor)
{
	Server_ProcessAttackAttributes(AttackAttributes, EnemyActor);
}

void UCharacterCombatManager::Server_ProcessAttackAttributes_Implementation(FAttackAttributes AttackAttributes,
	AActor* EnemyActor)
{
	ProcessStun(AttackAttributes);
	ProcessKnockup(AttackAttributes);
	ProcessKnockback(AttackAttributes);
	ProcessDamage(AttackAttributes);
}

void UCharacterCombatManager::HandleAttackMovement()
{
	if (AttackMoveDuration == 0 || (AttackMoveElapsedTime / AttackMoveDuration) >= 1)
	{
		return;
	}
	
	float Alpha = FEasing::ApplyEasing(AttackMoveEasing, AttackMoveElapsedTime / AttackMoveDuration);
	FVector MoveDistance = UKismetMathLibrary::VLerp(FVector::Zero(), AttackMoveDesiredDistance, Alpha);
		
	MoveDistance -= AttackMoveDistanceTravelled;
	if (FightingCharacterOwner->HasAuthority())
	{
		
		AttackMoveDistanceTravelled += MoveDistance;
		AttackMoveElapsedTime += GetWorld()->GetDeltaSeconds();
		FHitResult Hit;
		FightingCharacterOwner->GetCharacterMovement()->SafeMoveUpdatedComponent(MoveDistance, FightingCharacterOwner->GetActorRotation(), true, Hit);
	}
	else
	{
		FightingCharacterOwner->Client_AddActorOffset(MoveDistance);
	}
}

void UCharacterCombatManager::ActivateAttackMovement(float Duration, FVector DesiredDistance, EEasingFunc::Type Easing)
{
	if (FightingCharacterOwner->HasAuthority())
	{
		AttackMoveDuration = Duration;
		AttackMoveElapsedTime = 0;
		AttackMoveStartingLocation = FightingCharacterOwner->GetActorLocation();
		AttackMoveDesiredDistance = DesiredDistance;
		AttackMoveDistanceTravelled = FVector::Zero();
	}
	else 
	{
		Server_ActivateAttackMovement(Duration, DesiredDistance, Easing);
	}
}

void UCharacterCombatManager::Server_ActivateAttackMovement_Implementation(float Duration, FVector DesiredDistance, EEasingFunc::Type Easing)
{
	ActivateAttackMovement(Duration, DesiredDistance, Easing);
}

void UCharacterCombatManager::ProcessKnockback(const FAttackAttributes& AttackAttributes)
{
	bool AttackIsBlocked = CheckIfAttackBlocked(AttackAttributes);
	float FinalKnockbackDuration;
	float FinalKnockbackDistance;
	
	if (FightingCharacterOwner->IsGrounded())
	{
		// Modify block knockback if the player is blocking
		FinalKnockbackDuration = AttackIsBlocked ? AttackAttributes.AttributesAgainstBlocks.BlockingKnockbackDuration : AttackAttributes.AttributesAgainstGrounded.NormalKnockbackDuration;
		FinalKnockbackDistance =  AttackIsBlocked ? AttackAttributes.AttributesAgainstBlocks.BlockingKnockbackDistance : AttackAttributes.AttributesAgainstGrounded.NormalKnockbackDistance;
	}
	else
	{
		FinalKnockbackDuration = AttackAttributes.AttributesAgainstAerials.AerialKnockbackDuration;
		FinalKnockbackDistance = AttackAttributes.AttributesAgainstAerials.AerialKnockbackDistance;
	}
	
	FVector KnockBackDir = -FightingCharacterOwner->DirToEnemy * FinalKnockbackDistance;

	// Apply knockback
	if (FinalKnockbackDuration != 0 && !KnockBackDir.IsNearlyZero())
		ActivateAttackMovement(FinalKnockbackDuration, KnockBackDir);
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

void UCharacterCombatManager::ProcessStun(const FAttackAttributes& AttackAttributes)
{
	bool AttackIsBlocked = CheckIfAttackBlocked(AttackAttributes);
	
	float ModifiedStunDuration = AttackIsBlocked ? AttackAttributes.AttributesAgainstBlocks.BlockStunDuration : AttackAttributes.AttributesAgainstGrounded.NormalStunDuration;
	if (ModifiedStunDuration > 0)
	{
		this->StunDuration = ModifiedStunDuration;

		if (FightingCharacterOwner->IsGrounded())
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
			FightingCharacterOwner->RotateTowardsEnemy();
			if (!AttackIsBlocked && (AttackAttributes.HitBoxType == EHitBoxType::EHBT_Low))
			{
				FightingCharacterOwner->GetStateMachineManager()->PlayReactionState(EReactionState::ERS_AirStunL);
			}
			else if (!AttackIsBlocked && (AttackAttributes.HitBoxType == EHitBoxType::EHBT_High))
			{
				FightingCharacterOwner->GetStateMachineManager()->PlayReactionState(EReactionState::ERS_AirStunH);
			}
		}

		FightingCharacterOwner->GetCharacterMovement()->Velocity = FVector::ZeroVector;
	}
}

void UCharacterCombatManager::ProcessDamage(const FAttackAttributes& AttackAttributes)
{
	bool AttackIsBlocked = CheckIfAttackBlocked(AttackAttributes);
	
	if (HasSpecialAttributeTag(AttackAttributes.Attributes, ESpecialAttributes::ESA_Special) || !AttackIsBlocked)
	{
		FightingCharacterOwner->Server_ApplyDamage(AttackAttributes.Damage);
	}
}

void UCharacterCombatManager::RegisterSuccessfulHit()
{
	FightingCharacterOwner->GetStateMachineManager()->SetCurrentTransitionStatesSetToIdle();
	bHitOpponent = true;
}

void UCharacterCombatManager::Server_SetBlockState_Implementation(EBlockBoxType NewBlockState)
{
	this->BlockState = NewBlockState;
}

void UCharacterCombatManager::SetHitstunDuration(int32 StunFrames)
{
	if (FightingCharacterOwner->HasAuthority())
	{
		HitstopDuration = StunFrames;
	}
	else
	{
		Server_SetHitstunDuration(StunFrames);
	}
}

void UCharacterCombatManager::Server_SetHitstunDuration_Implementation(int32 StunFrames)
{
	SetHitstunDuration(StunFrames);
}



