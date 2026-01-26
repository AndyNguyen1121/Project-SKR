// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "FightingCharacter.generated.h"

class AFightingGameCamera;
class UCharacterInputManager;
class UInputMappingContext;

UCLASS()
class PROJECTSKR_API AFightingCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	AFightingCharacter();
	void HandleJumpInput();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	UPROPERTY(VisibleAnywhere)
	UCharacterInputManager* InputManager;
	
	
	void HandleHorizontalMovement();
	void HandleMovement();
	void HandleRotation();

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	UPROPERTY(EditAnywhere)
	UInputMappingContext* InputMappingContext;

	UFUNCTION(BlueprintCallable, BlueprintPure)
	UCharacterInputManager* GetInputManager();

	UPROPERTY(EditAnywhere)
	TSubclassOf<AFightingGameCamera> Camera;
};