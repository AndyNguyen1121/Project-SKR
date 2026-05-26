// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "UI/UINavigationPawn.h"
#include "ControllerSelectPawn.generated.h"

struct FInputActionValue;

DECLARE_DYNAMIC_DELEGATE_TwoParams(FOnMoveValue, int, MoveChange, class UControllerIcon*, IconToMove);
DECLARE_DYNAMIC_DELEGATE(FOnConfirm);
UCLASS(Blueprintable)
class PROJECTSKR_API AControllerSelectPawn : public AUINavigationPawn
{
	GENERATED_BODY()

public:
	// Sets default values for this pawn's properties
	AControllerSelectPawn();

protected:
	void AssignBinds(class UEnhancedInputComponent* PlayerInput) override;

protected:
	
	UFUNCTION(BlueprintCallable)
	void MoveIconRight(const FInputActionValue& Value);
	UFUNCTION(BlueprintCallable)
	void MoveIconLeft(const FInputActionValue& Value);
	
	void ConfirmSelect(const FInputActionValue& Value) override;
	void BackSelect(const FInputActionValue& Value) override;
	//UFUNCTION(BlueprintCallable)
	/*void MoveIconBy(int MoveBy);
	UFUNCTION(BlueprintCallable)
	void ConfirmSelect();*/

	UPROPERTY(EditAnywhere, Category = "Key Binds")
	class UInputAction* MoveRightAction;
	UPROPERTY(EditAnywhere, Category = "Key Binds")
	class UInputAction* MoveLeftAction;
	

public:
	FOnMoveValue OnMoveValue;

	FOnConfirm OnConfirm;

	class UControllerIcon* ControllerToMove;

	UPROPERTY(EditDefaultsOnly, Category = "Levels To Open")
	TSoftObjectPtr<UWorld> AfterControllerSelect;
};
