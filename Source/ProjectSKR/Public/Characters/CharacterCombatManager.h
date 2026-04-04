// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Kismet/KismetMathLibrary.h"
#include "CharacterCombatManager.generated.h"


struct FHitBoxInfo;
struct FAttackAttributes;
enum class ESpecialAttributes : uint8;
enum class EHitBoxType : uint8;
class AFightingCharacter;
enum class EBlockBoxType : uint8;

namespace EEasingFunc
{
	enum Type : int;
}

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class PROJECTSKR_API UCharacterCombatManager : public UActorComponent
{
	GENERATED_BODY()

public:
	// Sets default values for this component's properties
	UCharacterCombatManager();

protected:
	// Called when the game starts
	virtual void BeginPlay() override;
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

public:
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType,
	                           FActorComponentTickFunction* ThisTickFunction) override;

	UFUNCTION()
	void ProcessAttackAttributes(const FAttackAttributes& AttackAttributes, AActor* EnemyActor);

	UFUNCTION(Server, Reliable)
	void Server_ProcessAttackAttributes(FAttackAttributes AttackAttributes, AActor* EnemyActor);

	void HandleAttackMovement();

	void ActivateAttackMovement(float Duration, FVector DesiredDistance, EEasingFunc::Type Easing = EEasingFunc::Linear);

	UFUNCTION(Server, Reliable)
	void Server_ActivateAttackMovement(float Duration, FVector DesiredDistance, EEasingFunc::Type Easing = EEasingFunc::Linear);

	void ProcessKnockback(const FAttackAttributes& AttackAttributes);
	void ProcessKnockup(const FAttackAttributes& AttackAttributes);
	void ProcessStun(const FAttackAttributes& AttackAttributes);
	void ProcessDamage(const FAttackAttributes& AttackAttributes);

	void RegisterSuccessfulHit();

	UFUNCTION(Server, Reliable)
	void Server_SetBlockState(EBlockBoxType NewBlockState);

	UFUNCTION()
	void SetHitstunDuration(int32 StunFrames);

	UFUNCTION(Server, Reliable)
	void Server_SetHitstunDuration(int32 StunFrames);

public:
	// Flags
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	bool bIsPerformingAction;
	UPROPERTY(VisibleAnywhere)
	bool bIsPerformingSpecial;
	UPROPERTY(VisibleAnywhere)
	bool bCanMove = true;
	UPROPERTY(VisibleAnywhere, Replicated)
	bool bCanJump = true;
	UPROPERTY(VisibleAnywhere, Replicated)
	bool bCanRotate;
	UPROPERTY(VisibleAnywhere)
	bool bHitOpponent;
	UPROPERTY(VisibleAnywhere)
	bool bInputWindowActive;
	UPROPERTY(VisibleAnywhere)
	bool bIsInvincible;
	UPROPERTY(VisibleAnywhere, Replicated)
	bool bIsBlocking;
	UPROPERTY(VisibleAnywhere)
	bool bAttackCancelWindowActive;

	// Attack Movement
	UPROPERTY(Replicated)
	float AttackMoveElapsedTime;
	UPROPERTY(Replicated)
	float AttackMoveDuration;
	UPROPERTY(Replicated)
	FVector AttackMoveDesiredDistance;
	UPROPERTY(Replicated)
	FVector AttackMoveDistanceTravelled;
	UPROPERTY(Replicated)
	FVector AttackMoveStartingLocation;
	UPROPERTY(Replicated)
	TEnumAsByte<EEasingFunc::Type> AttackMoveEasing;

private:
	void FixedUpdate();
	
	void Knockup(float KnockUpForce);

	UFUNCTION(Server, Reliable)
	void Multicast_Knockup(float KnockUpForce);

	void HandleStunDuration();

	bool CheckIfAttackBlocked(const FAttackAttributes& AttackAttributes);

	bool HasSpecialAttributeTag(int32 FlagList, ESpecialAttributes SpecialAttribute);

	void HandleHitstopDuration();

private:
	AFightingCharacter* FightingCharacterOwner;
	
	// Stun
	UPROPERTY(EditAnywhere, meta=(AllowPrivateAccess))
	int32 StunDuration;

	UPROPERTY(EditAnywhere, meta=(AllowPrivateAccess))
	int32 MaxStunFrames;

	UPROPERTY(EditAnywhere, meta=(AllowPrivateAccess))
	int32 RecoveryAnimFrames;

	// Hitstop
	UPROPERTY(EditAnywhere, Replicated, meta=(AllowPrivateAccess))
	int32 HitstopDuration;

	// Fixed Update
	float FixedUpdateInterval = 1.0f / 60.0f;
	
	float FixedUpdateAccumulator = 0.0f;

	// Combat States
	UPROPERTY(Replicated, VisibleAnywhere, meta=(AllowPrivateAccess))
	EBlockBoxType BlockState;
	
};
