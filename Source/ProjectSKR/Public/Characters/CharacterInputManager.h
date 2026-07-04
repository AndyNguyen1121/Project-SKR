// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "InputActionValue.h"
#include "Components/ActorComponent.h"
#include "Containers/CircularQueue.h"
#include "Structs/BufferedInput.h"
#include "CharacterInputManager.generated.h"


class UFightingCharacterDataAsset;
class FLandedSignature;
struct FBufferedInput;
enum class EInputType : uint8;
class AFightingCharacter;
struct FInputActionValue;
class UEnhancedPlayerInput;
class UInputAction;

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class PROJECTSKR_API UCharacterInputManager : public UActorComponent
{
	GENERATED_BODY()

public:
	// Sets default values for this component's properties
	UCharacterInputManager();

	virtual void TickComponent(float DeltaTime, ELevelTick TickType,
							   FActorComponentTickFunction* ThisTickFunction) override;

	void FixedUpdate();
	
	void SetupInputs(UEnhancedInputComponent* PlayerInput);
	
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	void CleanupExpiredInputs(int MaxFrames);
	
	UFUNCTION(Server, Reliable)
	void Server_SetMoveAmount(float Value);

	UFUNCTION(Server, Reliable)
	void Server_SetLocalInputDirection(FVector2D Input);

	UFUNCTION(Server, Reliable)
	void Server_SetRawInput(FVector2D Input);

	UFUNCTION(Server, Reliable)
	void Server_SetBlockInput(bool IsBlocking);

	UFUNCTION(Server, Reliable)
	void Server_SetClampedMovementDirection(FVector2D Direction);

	UFUNCTION()
	bool CheckIfInputExists(EInputType Input, int32 FramesToCheck);
	
	UFUNCTION()
	bool CheckInputCriteria(const UFightingCharacterDataAsset* DataAsset);

	UFUNCTION()
	EInputType GetDirectionalInputInBuffer(EInputType InputType);

	/** Return true if an exemption is found. */
	UFUNCTION()
	bool CheckInputExemptions(TArray<EInputType> Exemptions, int FramesToCheck);

	UFUNCTION(BlueprintCallable)
	bool CheckInputsInBuffer(const TArray<EInputType>& InputsToSearch, int FramesToCheck, const UFightingCharacterDataAsset* DataAsset);
	
	// -1 left, 0 none, 1 right
	int GetCameraInputDir() const;

	UFUNCTION(BlueprintCallable)
	void DebugAttack();
public:
	AFightingCharacter* FightingCharacterOwner;
	
	// Input Actions
	UPROPERTY(EditAnywhere)
	UInputAction* LightAttackAction;
	UPROPERTY(EditAnywhere)
	UInputAction* HeavyAttackAction;
	UPROPERTY(EditAnywhere)
	UInputAction* SpecialAttackAction;
	UPROPERTY(EditAnywhere)
	UInputAction* GrabAction;
	UPROPERTY(EditAnywhere)
	UInputAction* MoveRightAction;
	UPROPERTY(EditAnywhere)
	UInputAction* MoveLeftAction;
	UPROPERTY(EditAnywhere)
	UInputAction* MoveUpAction;
	UPROPERTY(EditAnywhere)
	UInputAction* MoveDownAction;
	UPROPERTY(EditAnywhere)
	UInputAction* JumpAction;
	UPROPERTY(EditAnywhere)
	UInputAction* BlockAction;
	UPROPERTY(EditAnywhere)
	UInputAction* DashAction;
	UPROPERTY(EditAnywhere)
	UInputAction* PauseAction;
	UPROPERTY(EditAnywhere)
	UInputAction* ResetAction;
	
	// Movement Information
	UPROPERTY(Replicated, VisibleAnywhere, BlueprintReadOnly, Category=MovementInput)
	FVector2D RawMovementInput;

	UPROPERTY(Replicated, VisibleAnywhere, BlueprintReadOnly, Category=MovementInput)
	FVector2D LocalMovementDirection;

	UPROPERTY(Replicated, VisibleAnywhere, BlueprintReadOnly, Category=MovementInput)
	FVector2D ClampedMovementDirection;

	UPROPERTY(VisibleAnywhere)
	float LeftInputValue;
	UPROPERTY(VisibleAnywhere)
	float RightInputValue;
	UPROPERTY(VisibleAnywhere)
	float UpInputValue;
	UPROPERTY(VisibleAnywhere)
	float DownInputValue;

	UPROPERTY(Replicated, VisibleAnywhere, BlueprintReadOnly, Category=MovementInput)
	float MoveAmount;

	

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

	void HandleMovementInput();
	void EnableBlock(const FInputActionValue& Value);
	void DisableBlock(const FInputActionValue& Value);
	void HandleLightAttackInput(const FInputActionValue& Value);
	void HandleHeavyAttackInput(const FInputActionValue& Value);
	void HandleJumpInput(const FInputActionValue& Value);
	void HandleDashInput(const FInputActionValue& Value);
	void HandleGrabInput(const FInputActionValue& Value);
	void HandleSpecialInput(const FInputActionValue& Value);
	void TickInputBuffer();
	void BindVerticalMovementAxisInput(UEnhancedInputComponent* InputComponent, UInputAction* InputAction, float* Value, EInputType AxisType);
	void BindHorizontalMovementAxisInput(UEnhancedInputComponent* InputComponent, UInputAction* InputAction, float* Value,  FString Direction);
	void ConsumeInput(const TArray<EInputType>& InputsToRemove);
	int FindLastInput(EInputType InputType);
	//void PauseHoldFill(const FInputActionInstance& Value);
	void TriggerPause(const FInputActionValue& Value);
	void ResetPositions(const FInputActionValue& Value);

protected:
	// Input Buffer
	UPROPERTY(VisibleAnywhere)
	TArray<FBufferedInput> InputBuffer;

	UPROPERTY()
	APlayerController* CachedPC;

	UPROPERTY()
	APlayerCameraManager* CachedCamera;

	UPROPERTY()
	APawn* CachedPawn;

	float FixedUpdateInterval = 1.0f / 60.0f; 
	float FixedUpdateAccumulator = 0.0f;
};
