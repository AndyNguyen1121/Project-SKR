// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "FightingCharacter.generated.h"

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
	
	void HandleJumpInput();
	void PlayActionAnimation(
		UAnimMontage* Montage,
		bool IsPerformingAction = true,
		bool CanMove = false,
		bool CanJump = false);

	UFUNCTION(BlueprintCallable)
	void ResetValues(bool IsPerformingAction, bool CanMove, bool CanJump, bool SwitchToIdle);

	UFUNCTION(Server, Reliable)
	void ServerHandleJumpInput();
	void ServerHandleJumpInput_Implementation();

	UFUNCTION(Server, Reliable)
	void Server_PlayAnimMontage(UAnimMontage* Montage);
	void Server_PlayAnimMontage_Implementation(UAnimMontage* Montage);
	
	UFUNCTION(NetMulticast, Reliable)
	void Multicast_PlayAnimMontage(UAnimMontage* Montage);
	void Multicast_PlayAnimMontage_Implementation(UAnimMontage* Montage);

	UPROPERTY(EditAnywhere)
	UAnimMontage* TestMontage;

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

public:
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
	bool bIsPerformingAction;
	bool bIsPerformingSpecial;
	bool bCanMove = true;
	bool bCanJump = true;
	bool bHitOpponent;
	bool bInputWindowActive;
	bool bIsInvincible;
	bool bIsBlocking;
	

private:
	UPROPERTY(EditAnywhere, meta=(AllowPrivateAccess))
	float JumpVerticalForce;

	UPROPERTY(EditAnywhere, meta=(AllowPrivateAccess))
	float JumpForwardForce;
};