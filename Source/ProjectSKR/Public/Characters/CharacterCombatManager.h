// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Kismet/KismetMathLibrary.h"
#include "CharacterCombatManager.generated.h"


enum class EReactionState : uint8;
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

DECLARE_DELEGATE_OneParam(FOnUpdateComboMeter, float SpinOutPercent);
DECLARE_DELEGATE(FOnUpdateComboCount);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnDamageStopped, AFightingCharacter*, Character);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnStunDurationChanged, float, CurrentStunDuration, float, MaxStunDuration);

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
	void ProcessAttackAttributes(const FAttackAttributes& AttackAttributes, AActor* EnemyActor, int32 HitStopFrames, FVector AttackVelocity);

	UFUNCTION(Server, Reliable)
	void Server_ProcessAttackAttributes(FAttackAttributes AttackAttributes, AActor* EnemyActor, int32 HitStunFrames, FVector AttackVelocity);

	void ActivateAttackMovement(const FVector& Distance, bool OverrideVelocity);

	UFUNCTION(NetMulticast, Reliable)
	void Multicast_ActivateAttackMovement(const FVector& Distance, bool OverrideVelocity);

	UFUNCTION(Server, Reliable)
	void Server_ActivateAttackMovement(const FVector& Distance, bool OverrideVelocity);
	
	void ProcessKnockback(const FAttackAttributes& AttackAttributes, FVector AttackVelocity);
	void ProcessKnockBack(float Distance);
	
	void ProcessKnockup(const FAttackAttributes& AttackAttributes);
	void ProcessKnockup(float Distance);
	
	void ProcessStun(const FAttackAttributes& AttackAttributes, FVector AttackVelocity);
	void ProcessStun(int32 StunFrames);

	
	void ProcessDamage(const FAttackAttributes& AttackAttributes);
	void ProcessDamage(float Damage);

	UFUNCTION(Server, Reliable)
	void Server_DealDamageRawToEnemy(float Damage, EReactionState HitReaction, float KnockupDistance, float KnockbackDistance, int32 StunFrames);

	UFUNCTION(Server, Reliable)
	void Server_DealDamageRaw(float Damage, EReactionState HitReaction, float KnockupDistance, float KnockbackDistance, int32 StunFrames);

	void RegisterSuccessfulHit(EHitBoxType HitBoxType, bool PlaySFX = true);

	UFUNCTION(Server, Reliable)
	void Server_SetBlockState(EBlockBoxType NewBlockState);

	UFUNCTION()
	void SetHitstopDuration(int32 HitStopFrames);

	UFUNCTION(Server, Reliable)
	void Server_SetHitstopDuration(int32 StunFrames);

	bool HasSpecialAttributeTag(int32 FlagList, ESpecialAttributes SpecialAttribute);

	UFUNCTION()
	void StopAttackMovement();

	bool ResolveAttackMovementCollision();

	UFUNCTION(Server, Reliable)
	void Server_UpdateComboCounter(float Value);
	
	UFUNCTION(NetMulticast, Reliable)
	void Multicast_UpdateComboMeter(float Value);

	UFUNCTION(NetMulticast, Reliable)
	void Multicast_OnDamageStopped();

	UFUNCTION(Server, Reliable)
	void Server_SetAttackMoveIsActive(bool Active);

	UFUNCTION(Server, Reliable)
	void Server_SetAttackMoveCancelled(bool Active);

	UFUNCTION(Server, Reliable)
	void Server_SetCurrentAttackMoveVelocity(FVector Velocity);

	UFUNCTION(Server, Reliable)
	void Server_SetInvincibilityFrames(int32 Frames);
	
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
	UPROPERTY(Replicated, VisibleAnywhere)
	bool bIsKnockedDown;
	UPROPERTY(Replicated, VisibleAnywhere)
	bool bAttackMoveIsActive;
	UPROPERTY(VisibleAnywhere)
	bool bStopAttackMoveOnHit;
	UPROPERTY(Replicated, VisibleAnywhere)
	bool bAttackMoveCancelled;

	UPROPERTY(Replicated)
	FVector CurrentAttackMoveVelocity;

	FOnUpdateComboMeter OnUpdateComboMeter;
	FOnUpdateComboCount OnUpdateComboCount;

	FOnDamageStopped OnDamageStopped;
	FOnStunDurationChanged OnStunDurationChanged;
	
	// Hitstop
	UPROPERTY(EditAnywhere, Replicated, meta=(AllowPrivateAccess))
	int32 HitstopDuration;

	// Stun
	UPROPERTY(Replicated, EditAnywhere, meta=(AllowPrivateAccess))
	int32 CurrentStunDuration;

	UPROPERTY(Replicated, EditAnywhere, meta=(AllowPrivateAccess))
	int32 AppliedStunDuration;

	// IFrames
	UPROPERTY(Replicated, VisibleAnywhere)
	int32 IFrames;

private:
	void FixedUpdate();
	
	void Knockup(float KnockUpForce);

	UFUNCTION(Server, Reliable)
	void Multicast_Knockup(float KnockUpForce);

	void HandleStunDuration();
	
	void HandleInvincibiltyFrames();

	bool CheckIfAttackBlocked(const FAttackAttributes& AttackAttributes);
	
	void HandleHitstopDuration();

	UFUNCTION()
	void HandleKnockdownTransitions();

	UFUNCTION(Server, Reliable)
	void Server_StopMovement();

	UFUNCTION()
	void AddToComboMeter(int ComboAddition, int ComboStarter);

	void ResetComboMeter();

	UFUNCTION(NetMulticast, Reliable)
	void Multicast_OnUpdateComboCount();

	UFUNCTION(NetMulticast, Reliable)
	void Multicast_OnStunDurationChanged();

private:
	AFightingCharacter* FightingCharacterOwner;

	UPROPERTY(EditAnywhere, meta=(AllowPrivateAccess))
	int32 MaxStunFrames;

	UPROPERTY(EditAnywhere, meta=(AllowPrivateAccess))
	int32 RecoveryAnimFrames;

	// Fixed Update
	float FixedUpdateInterval = 1.0f / 60.0f;
	
	float FixedUpdateAccumulator = 0.0f;

	// Combat States
	UPROPERTY(Replicated, VisibleAnywhere, meta=(AllowPrivateAccess))
	EBlockBoxType BlockState;

	// Combo meter 
	UPROPERTY(Replicated, VisibleAnywhere, meta=(AllowPrivateAccess))
	float ComboLimiter;

	UPROPERTY(Replicated, VisibleAnywhere, meta=(AllowPrivateAccess))
	float ComboMeter;

	float HitstopAccumulator;
	
};
