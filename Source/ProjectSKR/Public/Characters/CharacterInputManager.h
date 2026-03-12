// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "CharacterInputManager.generated.h"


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

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

	void HandleMovementInput();
	void HandleBlockInput(const FInputActionValue& Value);
	void HandleLightAttackInput(const FInputActionValue& Value);
	void HandleHeavyAttackInput(const FInputActionValue& Value);
	void HandleJumpInput(const FInputActionValue& Value);
	void HandleDashInput(const FInputActionValue& Value);
	void HandleGrabInput(const FInputActionValue& Value);
	void TickInputBuffer();
	void BindVerticalMovementAxisInput(UEnhancedInputComponent* InputComponent, UInputAction* InputAction, float* Value, EInputType AxisType);
	void BindHorizontalMovementAxisInput(UEnhancedInputComponent* InputComponent, UInputAction* InputAction, float* Value,  FString Direction);

	// Input Buffer
	UPROPERTY(VisibleAnywhere, Replicated)
	TArray<FBufferedInput> InputBuffer;

	APlayerController* CachedPC;
	APlayerCameraManager* CachedCamera;
	APawn* CachedPawn;

	float FixedUpdateInterval = 1.0f / 60.0f; 
	float FixedUpdateAccumulator = 0.0f;
	void FixedUpdate();

public:
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType,
	                           FActorComponentTickFunction* ThisTickFunction) override;
	

	void SetupInputs(UEnhancedInputComponent* PlayerInput);
	
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	AFightingCharacter* FightingCharacter;

	UFUNCTION()
	void ClearBufferOnLanded(const FHitResult& Hit);
	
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

	// Blocking
	UPROPERTY(Replicated, VisibleAnywhere, BlueprintReadOnly, Category=MovementInput)
	bool bIsBlocking;
	
	// Movement Information
	UPROPERTY(Replicated, VisibleAnywhere, BlueprintReadOnly, Category=MovementInput)
	FVector2D RawMovementInput;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category=MovementInput)
	FVector2D MovementDirection;

	UPROPERTY(Replicated, VisibleAnywhere, BlueprintReadOnly, Category=MovementInput)
	FVector2D LocalMovementDirection;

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

	UFUNCTION(Server, Reliable)
	void SetMoveAmount(float Value);

	UFUNCTION(Server, Reliable)
	void SetLocalInputDirection(FVector2D Input);

	UFUNCTION(Server, Reliable)
	void SetRawInput(FVector2D Input);

	UFUNCTION(Server, Reliable)
	void SetBlockInput(bool IsBlocking);

	UFUNCTION(BlueprintCallable)
	bool CheckInputsInBuffer(const TArray<EInputType>& InputsToSearch, int FramesToCheck);
};
