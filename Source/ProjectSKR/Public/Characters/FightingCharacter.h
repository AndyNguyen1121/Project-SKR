// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "Kismet/KismetMathLibrary.h"
#include "Game/GameManagers/FightingResetManager.h"
#include "FightingCharacter.generated.h"
enum class ECharacterName : uint8;
class UCharacterAudioManager;
class UCharacterEffectsManager;
class UCharacterActionManager;
class AFightingGameState;
class AFightingGameMode;
class UBoxComponent;
class UCharacterCombatManager;
enum class ESpecialAttributes : uint8;
enum class EHitBoxType : uint8;
enum class EBlockBoxType : uint8;
class FEasing;
class UBattleUI;
struct FAttackAttributes;
class UCharacterBoxManager;
class UCharacterStateMachineManager;
class AFightingGameCamera;
class UCharacterInputManager;
class UInputMappingContext;
struct FCharacterChromaData;



DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnCharacterLanded);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnPushBoxCollision);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FOnDamageTaken, AFightingCharacter*, Character, float, RemainingHealth, float, DamageTaken);
//DECLARE_DELEGATE_OneParam(FOnPausedSelected, AFightingCharacter* Character);
UCLASS()
class PROJECTSKR_API AFightingCharacter : public ACharacter
{
	GENERATED_BODY()

	friend class UCharacterCombatManager;
public:
	AFightingCharacter();
	virtual void Tick(float DeltaTime) override;
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	void SetChromaInfo(FCharacterChromaData ChromaData);

	void PlayActionAnimation(
		UAnimMontage* Montage,
		bool IsPerformingAction = true,
		bool CanMove = false,
		bool CanJump = false,
		bool CanRotate = false);
	
	UFUNCTION(BlueprintCallable, BlueprintPure)
	FORCEINLINE UCharacterInputManager* GetInputManager() const { return InputManager; }

	UFUNCTION(BlueprintCallable, BlueprintPure)
	FORCEINLINE UCharacterBoxManager* GetBoxManager() const { return BoxManager; }

	UFUNCTION(BlueprintCallable, BlueprintPure)
	FORCEINLINE UCharacterStateMachineManager* GetStateMachineManager() const { return StateMachineManager; }

	UFUNCTION(BlueprintCallable, BlueprintPure)
	FORCEINLINE UCharacterCombatManager* GetCombatManager() const { return CombatManager; }

	UFUNCTION(BlueprintCallable, BlueprintPure)
	FORCEINLINE UCharacterActionManager* GetActionManager() const { return ActionManager; }

	UFUNCTION(BlueprintCallable, BlueprintPure)
	FORCEINLINE UCharacterEffectsManager* GetEffectsManager() const { return EffectsManager; }
	
	UFUNCTION(BlueprintCallable, BlueprintPure)
	FORCEINLINE UCharacterAudioManager* GetAudioManager() const { return AudioManager; }

	UFUNCTION()
	FORCEINLINE float GetHealth() const  { return Health; }

	UFUNCTION()
	FORCEINLINE float GetMaxHealth() const { return MaxHealth; }

	FORCEINLINE float GetTimeSinceLastGrounded() const { return TimeSinceLastGrounded; }

	UFUNCTION(BlueprintCallable, BlueprintPure)
	FORCEINLINE AFightingCharacter* GetEnemy() const { return Enemy; }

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

	UFUNCTION()
	void CancelAnimMontage();

	UFUNCTION(Server, Reliable)
	void Server_CancelAnimMontage();

	UFUNCTION()
	void CancelAirAttackAnimation();
	
	UFUNCTION(Server, Reliable)
	void Server_HandleJumpInput(int Direction);

	UFUNCTION(Client, Reliable)
	void Client_AddActorOffset(const FVector& Delta);

	UFUNCTION(Server, Reliable)
	void Server_AddActorWorldOffset(FVector Offset);

	UFUNCTION(NetMulticast, Reliable)
	void Multicast_AddActorWorldOffset(FVector Offset);

	UFUNCTION(NetMulticast, Reliable)
	void Multicast_AddActorWorldRotation(FRotator Rotation);
	
	UFUNCTION(Server, Reliable)
	void Server_SetMovementMode(EMovementMode MovementMode);

	UFUNCTION(Server, Reliable, BlueprintCallable)
	void Server_SetCanRotate(bool CanRotate);

	UFUNCTION(Server, Reliable)
	void Server_SetIsKnockedDown(bool IsKnocked);

	virtual void PossessedBy(AController* NewController) override;

	void HandleTimeSinceLastGrounded();

	bool IsGrounded();

	void RotateTowardsEnemy();

	UFUNCTION(Server, Reliable)
	void Server_RotateTowardsEnemy();

	UFUNCTION(Server, Reliable)
	void Server_SetIsOverlapping(bool active);

	UFUNCTION(Server, Reliable)
	void Server_LaunchCharacter(FVector LaunchVelocity, bool OverrideXY, bool OverrideZ);

	UFUNCTION(NetMulticast, Reliable)
	void Multicast_LaunchCharacter(FVector LaunchVelocity, bool OverrideXY, bool OverrideZ);

	FVector GetCharacterCameraFacingDirection();

	float GetDistanceToEnemy();
	
	void HandlePushBoxCollision();

	FVector GetDirectionToEnemy();

	// GRAVITY 

	UFUNCTION(Server, Reliable)
	void Server_ChangeGravity(float GravityScale, bool StopCurrentVelocity);

	UFUNCTION(NetMulticast, Reliable)
	void Multicast_ChangeGravity(float GravityScale, bool StopCurrentVelocity);
	
	void ChangeGravity(float GravityScale, bool StopCurrentVelocity);

	UFUNCTION(Server, Reliable)
	void Server_StartGravityCurve(FRuntimeFloatCurve NewCurve, float Duration, bool StopCurrentVelocity);
	
	UPROPERTY(ReplicatedUsing=OnRep_GravityEffectChanged)
	FRuntimeFloatCurve CurrentGravityCurve;

	UFUNCTION()
	void OnRep_GravityEffectChanged();

	// Tick-driven evaluation (no elapsed time replicated)
	void EvaluateGravityCurve(float DeltaTime);
	
	void ResetAttackMovementValues();

	UFUNCTION(Server, Reliable)
	void Server_ForceCheckCollision();

	FVector ClampDirToEnemy(FVector Direction);

	UFUNCTION()
	void OnGamestateChanged(EGameState NewState);
	//void OnGamestateChanged_Implementation(EGameState NewState);

	UFUNCTION(Server, Reliable, BlueprintCallable)
	void Server_ActivatePushBoxCollisions(bool Active);

	UFUNCTION(BlueprintCallable)
	void SetCameraTrackingActive(bool Active);

	UFUNCTION(Client, Reliable)
	void Client_SetCameraTrackingActive(bool Active);

	UFUNCTION(Server, Reliable)
	void Server_ApplyDamage(float Damage);

	UFUNCTION()
	class UDataTable* GetChromaData();

	void HookupRest(FOnRoundReset& RoundResetDelegate, FTransform spawnPoint);
	
	void ResetRound();
public:
	UPROPERTY(EditAnywhere)
	UInputMappingContext* InputMappingContext;

	// Camera
	UPROPERTY(EditAnywhere)
	TSubclassOf<AFightingGameCamera> Camera;

	UPROPERTY(BlueprintReadWrite, VisibleAnywhere)
	AFightingGameCamera* CachedCamera;

	// UI
	UPROPERTY(BlueprintReadWrite)
	UBattleUI* BattleUI;

	UPROPERTY(EditDefaultsOnly)
	TSubclassOf<UUserWidget> PlayerUI;

	FOnCharacterLanded OnCharacterLanded;

	FOnPushBoxCollision OnPushBoxCollided;

	bool CanDamageCharacter(FAttackAttributes AttackAttributes);

	UPROPERTY(Replicated, VisibleAnywhere)
	bool bIsOverlapping;

	UPROPERTY()
	AFightingGameState* CachedGameState;

	float InitialGravityScale;

	// GRAVITY

	UPROPERTY(ReplicatedUsing=OnRep_GravityEffectChanged, VisibleAnywhere)
	float GravityEffectStartTime;   

	UPROPERTY(ReplicatedUsing=OnRep_GravityEffectChanged, VisibleAnywhere)
	float GravityEffectDuration;    

	UPROPERTY(ReplicatedUsing=OnRep_GravityEffectChanged, VisibleAnywhere)
	bool bGravityEffectActive;

	UPROPERTY(ReplicatedUsing=OnRep_GravityEffectChanged, VisibleAnywhere)
	bool bStopVelocityOnInitialGravityEffect;

	UPROPERTY(EditDefaultsOnly)
	TSubclassOf<class UPauseMenu> PauseMenuWidgetRef;

	UPROPERTY(BlueprintReadWrite)
	class UPauseMenu* PauseMenuWidget;

	// Called in Multicast_OnDamageTaken
	FOnDamageTaken OnDamageTaken;

	UPROPERTY(Replicated);
	bool bIsPushBoxActive;

	UPROPERTY(EditAnywhere)
	ECharacterName Name;
	//FOnPausedSelected OnPauseSelected;
	
protected:
	
	void HandleMovement();
	
	void HandleRotation();
	
protected:
	
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	void SetCollisionLayerBasedOnGroundedState();

	UPROPERTY(VisibleAnywhere)
	UCharacterInputManager* InputManager;

	UPROPERTY(VisibleAnywhere)
	UCharacterBoxManager* BoxManager;

	UPROPERTY(EditAnywhere, Instanced)
	UCharacterStateMachineManager* StateMachineManager;

	UPROPERTY(VisibleAnywhere)
	UCharacterCombatManager* CombatManager;

	UPROPERTY(VisibleAnywhere)
	UCharacterActionManager* ActionManager;

	UPROPERTY(VisibleAnywhere)
	UCharacterEffectsManager* EffectsManager;

	UPROPERTY(VisibleAnywhere)
	UCharacterAudioManager* AudioManager;

	UPROPERTY(VisibleAnywhere, Instanced)
	UBoxComponent* PushBox;
	
	float TimeSinceLastJumped;

	UPROPERTY(BlueprintReadOnly)
	AFightingCharacter* Enemy;

	UPROPERTY(EditDefaultsOnly, Category = "Chromas")
	class UDataTable* ChromaDataTable;

	FTransform StartLocation;

private:
	
	UFUNCTION()
	void OnRep_SetHealth(float Value);

	UFUNCTION()
	void OnRep_SetMaxHealth(float Value);

	UFUNCTION(Server, Reliable)
	void Server_Heal(float HealAmount);
	
	UFUNCTION(Server, Reliable)
	void Server_SetJumpBool(bool CanJump);

	UFUNCTION()
	void EnablePushBoxBehavior(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

	UFUNCTION()
	void DisablePushBoxBehavior(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex);

	void FixedUpdate(float DeltaTime);

	UFUNCTION(NetMulticast, Reliable)
	void Multicast_OnDamageTaken(float RemainingHealth, float DamageTaken);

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

	// Time above ground
	float TimeSinceLastGrounded;

	// Fixed Update
	float FixedUpdateInterval = 1.0f / 60.0f;
	
	float FixedUpdateAccumulator = 0.0f;


	
	
};