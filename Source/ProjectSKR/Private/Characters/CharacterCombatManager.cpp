// Fill out your copyright notice in the Description page of Project Settings.


#include "Characters/CharacterCombatManager.h"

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

		if (RecoveryAnimFrames == StunDuration)
		{
			//StateMachineManager->Multicast_SwitchStateWithString(FName("FDA_Zura_StunLReco"));
			FightingCharacterOwner->Multicast_CancelAnimMontage();
		}
		
	}
}

bool UCharacterCombatManager::CheckIfAttackBlocked(EHitBoxType HitBoxType)
{
	return (HitBoxType == EHitBoxType::EHBT_High && BlockState == EBlockBoxType::EBBT_High ||
	HitBoxType == EHitBoxType::EHBT_High && BlockState == EBlockBoxType::EBBT_Low ||
	HitBoxType == EHitBoxType::EHBT_Low && BlockState == EBlockBoxType::EBBT_Low ||
	HitBoxType == EHitBoxType::EHBT_Overhead && BlockState == EBlockBoxType::EBBT_High);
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
	if ((AttackMoveElapsedTime / AttackMoveDuration) >= 1)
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
	bool AttackIsBlocked = CheckIfAttackBlocked(AttackAttributes.HitBoxType);
	
	float ModifiedKnockbackDuration = AttackIsBlocked ? AttackAttributes.AttributesAgainstBlocks.BlockingKnockbackDuration : AttackAttributes.AttributesAgainstGrounded.NormalKnockbackDuration;
	float ModifiedKnockbackDistance =  AttackIsBlocked ? AttackAttributes.AttributesAgainstBlocks.BlockingKnockbackDistance : AttackAttributes.AttributesAgainstGrounded.NormalKnockbackDistance;
	FVector KnockBackDir = -FightingCharacterOwner->DirToEnemy * ModifiedKnockbackDistance;
	ActivateAttackMovement(ModifiedKnockbackDuration, KnockBackDir);
}

void UCharacterCombatManager::ProcessKnockup(const FAttackAttributes& AttackAttributes)
{
	if (AttackAttributes.AttributesAgainstGrounded.NormalKnockUp > 0)	
		Knockup(AttackAttributes.AttributesAgainstGrounded.NormalKnockUp);
}

void UCharacterCombatManager::ProcessStun(const FAttackAttributes& AttackAttributes)
{
	bool AttackIsBlocked = CheckIfAttackBlocked(AttackAttributes.HitBoxType);
	
	float ModifiedStunDuration = AttackIsBlocked ? AttackAttributes.AttributesAgainstBlocks.BlockStunDuration : AttackAttributes.AttributesAgainstGrounded.NormalStunDuration;
	if (ModifiedStunDuration > 0)
	{
		this->StunDuration = ModifiedStunDuration;

		if (!AttackIsBlocked && (AttackAttributes.HitBoxType == EHitBoxType::EHBT_Low))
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
}

void UCharacterCombatManager::ProcessDamage(const FAttackAttributes& AttackAttributes)
{
	bool AttackIsBlocked = CheckIfAttackBlocked(AttackAttributes.HitBoxType);
	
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



