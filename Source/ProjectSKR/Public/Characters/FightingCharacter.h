// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "Kismet/KismetMathLibrary.h"
#include "FightingCharacter.generated.h"

enum class ESpecialAttributes : uint8;
enum class EHitBoxType : uint8;
enum class EBlockBoxType : uint8;

namespace EEasingFunc
{
	enum Type : int;
}

class FEasing;
class UBattleUI;
struct FAttackAttributes;
class UCharacterBoxManager;
class UCharacterStateMachineManager;
class AFightingGameCamera;
class UCharacterInputManager;
class UInputMappingContext;

UCLASS()
class PROJECTSKR_API AFightingCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	AFightingCharacter();
	virtual void Tick(float DeltaTime) override;
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	void PlayActionAnimation(
		UAnimMontage* Montage,
		bool IsPerformingAction = true,
		bool CanMove = false,
		bool CanJump = false,
		bool CanRotate = false);
	
	UFUNCTION(BlueprintCallable, BlueprintPure)
	UCharacterInputManager* GetInputManager();

	UFUNCTION(BlueprintCallable, BlueprintPure)
	UCharacterBoxManager* GetBoxManager();

	UFUNCTION(BlueprintCallable, BlueprintPure)
	UCharacterStateMachineManager* GetStateMachineManager();

	UFUNCTION()
	float GetHealth();

	UFUNCTION()
	float GetMaxHealth();

	UFUNCTION(BlueprintCallable)
	void ResetValues(bool IsPerformingAction, bool CanMove, bool CanJump, bool SwitchToIdle, bool CanRotate);

	// Jump in Camera Direction
	void InitiateJump(int Direction);

	// Dash in Camera Direction
	void InitiateDash(int Direction, float Duration);

	UFUNCTION(Server, Reliable)
	void Server_PlayAnimMontage(UAnimMontage* Montage);
	
	UFUNCTION(NetMulticast, Reliable)
	void Multicast_PlayAnimMontage(UAnimMontage* Montage);

	UFUNCTION(NetMulticast, Reliable)
	void Multicast_CancelAnimMontage();

	void CancelAnimMontage();

	UFUNCTION(Server, Reliable)
	void Server_CancelAnimMontage();
	
	UFUNCTION(Server, Reliable)
	void Server_SetAttackMoveElapsedTime(float NewElapsedTime);

	UFUNCTION(Server, Reliable)
	void Server_SetAttackMoveDuration(float NewDuration);

	UFUNCTION(Server, Reliable)
	void Server_SetAttackMoveDesiredDistance(const FVector& NewDistance);

	UFUNCTION(Server, Reliable)
	void Server_SetAttackMoveDistanceTravelled(const FVector& NewDistanceTravelled);

	UFUNCTION(Server, Reliable)
	void Server_SetAttackMoveStartingLocation(const FVector& NewLocation);

	UFUNCTION(Server, Reliable)
	void Server_HandleJumpInput(int Direction);

	UFUNCTION(Client, Reliable)
	void Client_AddActorOffset(const FVector& Delta);

	UFUNCTION(Server, Reliable)
	void Server_SetJumpBool(bool CanJump);

	UFUNCTION(Server, Reliable)
	void Server_SetCanRotate(bool CanRotate);

	UFUNCTION(Server, Reliable)
	void Server_AddActorWorldOffset(FVector Offset);

	UFUNCTION(Server, Reliable)
	void Server_SetMovementMode(EMovementMode MovementMode);

	UFUNCTION()
	void UpdateDirToEnemy();

	UFUNCTION()
	void ProcessDamage(FAttackAttributes AttackAttributes, AActor* EnemyActor);

	UFUNCTION(Server, Reliable)
	void Server_ProcessDamage(FAttackAttributes AttackAttributes, AActor* EnemyActor);

	void HandleAttackMovement();

	void ActivateAttackMovement(float Duration, FVector DesiredDistance, TEnumAsByte<EEasingFunc::Type> Easing = EEasingFunc::Type::Linear);

	void RegisterSuccessfulHit();

	virtual void PossessedBy(AController* NewController) override;

	UFUNCTION(Server, Reliable)
	void Server_SetBlockState(EBlockBoxType NewBlockState);

	UFUNCTION()
	void SetHitstunDuration(int32 StunFrames);

	UFUNCTION(Server, Reliable)
	void Server_SetHitstunDuration(int32 StunFrames);

public:

	UPROPERTY(EditAnywhere)
	UAnimMontage* TestMontage;

	UPROPERTY(EditAnywhere)
	UInputMappingContext* InputMappingContext;

	// Camera
	UPROPERTY(EditAnywhere)
	TSubclassOf<AFightingGameCamera> Camera;

	UPROPERTY()
	AActor * CachedCamera;

	// UI
	UPROPERTY(BlueprintReadWrite)
	UBattleUI* BattleUI;

	UPROPERTY(EditDefaultsOnly)
	TSubclassOf<UUserWidget> PlayerUI;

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
	
	UPROPERTY()
	FVector DirToEnemy;

protected:
	
	void HandleMovement();
	
	void HandleRotation();
	
protected:
	
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	UPROPERTY(VisibleAnywhere)
	UCharacterInputManager* InputManager;

	UPROPERTY(VisibleAnywhere)
	UCharacterBoxManager* BoxManager;

	UPROPERTY(EditAnywhere, Instanced)
	UCharacterStateMachineManager* StateMachineManager;
	
	float TimeSinceLastJumped;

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
	
	UFUNCTION()
	void OnRep_SetHealth(float Value);

	UFUNCTION()
	void OnRep_SetMaxHealth(float Value);

	UFUNCTION(Server, Reliable)
	void Server_ApplyDamage(float Damage);

	UFUNCTION(Server, Reliable)
	void Server_Heal(float HealAmount);
	
	void Knockup(float KnockUpForce);

	UFUNCTION(Server, Reliable)
	void Multicast_Knockup(float KnockUpForce);

	void HandleStunDuration();

	bool CheckIfAttackBlocked(EHitBoxType HitBoxType);

	bool HasSpecialAttributeTag(int32 FlagList, ESpecialAttributes SpecialAttribute);

	void FixedUpdate();

	void HandleHitstopDuration();

private:
	
	UPROPERTY(ReplicatedUsing=OnRep_SetHealth, VisibleAnywhere, meta=(AllowPrivateAccess))
	float Health;

	UPROPERTY(ReplicatedUsing=OnRep_SetMaxHealth, VisibleAnywhere, meta=(AllowPrivateAccess))
	float MaxHealth = 1000.f; // placeholder

	// Jump
	
	UPROPERTY(EditAnywhere, meta=(AllowPrivateAccess), Category=Movement)
	float JumpVerticalForce;

	UPROPERTY(EditAnywhere, meta=(AllowPrivateAccess), Category=Movement)
	float JumpForwardForce;

	// Dash
	UPROPERTY(EditAnywhere, meta=(AllowPrivateAccess), Category=Movement)
	float DashDistance;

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