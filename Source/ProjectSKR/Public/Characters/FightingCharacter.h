// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "FightingCharacter.generated.h"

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
		bool CanJump = false, bool CanRotate = false);

	UFUNCTION(BlueprintCallable)
	void ResetValues(bool IsPerformingAction, bool CanMove, bool CanJump, bool SwitchToIdle, bool CanRotate);

	UFUNCTION(Server, Reliable)
	void Server_HandleJumpInput(int Direction);

	UFUNCTION(Server, Reliable)
	void Server_PlayAnimMontage(UAnimMontage* Montage);
	
	UFUNCTION(NetMulticast, Reliable)
	void Multicast_PlayAnimMontage(UAnimMontage* Montage);

	UPROPERTY(EditAnywhere)
	UAnimMontage* TestMontage;

	UPROPERTY(EditAnywhere)
	UInputMappingContext* InputMappingContext;

	UFUNCTION(BlueprintCallable, BlueprintPure)
	UCharacterInputManager* GetInputManager();

	UFUNCTION(BlueprintCallable, BlueprintPure)
	UCharacterBoxManager* GetBoxManager();

	UFUNCTION(BlueprintCallable, BlueprintPure)
	UCharacterStateMachineManager* GetStateMachineManager();

	UPROPERTY(EditAnywhere)
	TSubclassOf<AFightingGameCamera> Camera;

	// Flags
	UPROPERTY(VisibleAnywhere)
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
	UPROPERTY(VisibleAnywhere)
	bool bIsBlocking;
	

	UPROPERTY(Replicated, VisibleAnywhere)
	float AttackMoveElapsedTime;
	UPROPERTY(Replicated, VisibleAnywhere)
	float AttackMoveDuration;
	UPROPERTY(Replicated, VisibleAnywhere)
	FVector AttackMoveDesiredDistance;
	UPROPERTY(Replicated, VisibleAnywhere)
	FVector AttackMoveDistanceTravelled;
	UPROPERTY(Replicated, VisibleAnywhere)
	FVector AttackMoveStartingLocation;

	UPROPERTY()
	FVector DirToEnemy;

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

	UFUNCTION(Client, Reliable)
	void Client_AddActorOffset(const FVector& Delta);

	UFUNCTION(Server, Reliable)
	void Server_SetJumpBool(bool CanJump);

	UFUNCTION(Server, Reliable)
	void Server_SetCanRotate(bool CanRotate);

	UFUNCTION(Server, Reliable)
	void Server_AddActorWorldOffset(FVector Offset);

	UFUNCTION()
	void UpdateDirToEnemy();

	UFUNCTION()
	void ProcessDamage(FAttackAttributes AttackAttributes, AActor* EnemyActor);

	UFUNCTION(Server, Reliable)
	void Server_ProcessDamage(FAttackAttributes AttackAttributes, AActor* EnemyActor);

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	UPROPERTY(VisibleAnywhere)
	UCharacterInputManager* InputManager;

	UPROPERTY(VisibleAnywhere)
	UCharacterBoxManager* BoxManager;

	UPROPERTY(EditAnywhere, Instanced)
	UCharacterStateMachineManager* StateMachineManager;
	
	void HandleMovement();
	void HandleRotation();
	
	float TimeSinceLastJumped;

	UFUNCTION()
	void DamageFighter(
		AActor* DamagedActor,
		float Damage,
		AController* InstigatedBy,
		FVector HitLocation,
		UPrimitiveComponent* FHitComponent,
		FName BoneName,
		FVector ShotFromDirection,
		const UDamageType* DamageType,
		AActor* DamageCauser);
	
private:
	UPROPERTY(EditAnywhere, meta=(AllowPrivateAccess))
	float JumpVerticalForce;

	UPROPERTY(EditAnywhere, meta=(AllowPrivateAccess))
	float JumpForwardForce;

	void HandleStunDuration();

	UPROPERTY(EditAnywhere, meta=(AllowPrivateAccess))
	int32 StunDuration;

	UPROPERTY(EditAnywhere, meta=(AllowPrivateAccess))
	int32 MaxStunFrames;

	UPROPERTY(EditAnywhere, meta=(AllowPrivateAccess))
	int32 RecoveryAnimFrames;

	float FixedUpdateInterval = 1.0f / 60.0f;
	
	float FixedUpdateAccumulator = 0.0f;

	void FixedUpdate();
};