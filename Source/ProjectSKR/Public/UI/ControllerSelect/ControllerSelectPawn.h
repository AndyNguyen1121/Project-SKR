// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "ControllerSelectPawn.generated.h"

struct FInputActionValue;

DECLARE_DYNAMIC_DELEGATE_TwoParams(FOnMoveValue, int, MoveChange, class UControllerIcon*, IconToMove);
DECLARE_DYNAMIC_DELEGATE(FOnConfirm);
UCLASS(Blueprintable)
class PROJECTSKR_API AControllerSelectPawn : public APawn
{
	GENERATED_BODY()

public:
	// Sets default values for this pawn's properties
	AControllerSelectPawn();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	void PossessedBy(AController* NewController) override;
public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	//virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

protected:
	/*
	UFUNCTION(BlueprintCallable)
	void MoveIconRight(const FInputActionValue& Value);
	UFUNCTION(BlueprintCallable)
	void MoveIconLeft(const FInputActionValue& Value);
	UFUNCTION(BlueprintCallable)
	void ConfirmSelect(const FInputActionValue& Value);*/
	UFUNCTION(BlueprintCallable)
	void MoveIconBy(int MoveBy);
	UFUNCTION(BlueprintCallable)
	void ConfirmSelect();

protected:
	UPROPERTY(BlueprintReadOnly, EditDefaultsOnly)
	class UInputMappingContext* InputMapping;
	/*
	UPROPERTY(EditAnywhere)
	class UInputAction* MoveRightAction;
	UPROPERTY(EditAnywhere)
	class UInputAction* MoveLeftAction;
	UPROPERTY(EditAnywhere)
	class UInputAction* Confirm;*/

public:
	FOnMoveValue OnMoveValue;

	FOnConfirm OnConfirm;

	class UControllerIcon* ControllerToMove;

};
