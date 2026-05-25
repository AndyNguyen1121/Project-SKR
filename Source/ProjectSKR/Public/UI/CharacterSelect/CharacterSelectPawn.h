// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "UI/UINavigationPawn.h"
#include "CharacterSelectPawn.generated.h"

DECLARE_DYNAMIC_DELEGATE_TwoParams(FOnDoneWithPlayer, bool, IsDone, class ACharacterSelectPawn*, Pawn);
UCLASS(Blueprintable)
class PROJECTSKR_API ACharacterSelectPawn : public AUINavigationPawn
{
	GENERATED_BODY()

public:
	// Sets default values for this pawn's properties
	ACharacterSelectPawn();

protected:

	UFUNCTION(BlueprintCallable)
	void DoneWithPlayer(bool isDone, ACharacterSelectPawn* pawn);

	void AssignBinds(class UEnhancedInputComponent* PlayerInput) override;

	void ConfirmSelect(const FInputActionValue& Value) override;
	void BackSelect(const FInputActionValue& Value);
	void MoveRight(const FInputActionValue& Value);
	void MoveLeft(const FInputActionValue& Value);
	void MoveUp(const FInputActionValue& Value);
	void MoveDown(const FInputActionValue& Value);

public:
	
	UPROPERTY(BlueprintReadWrite)
	class UCharacterSelectUI* UI;

	FOnDoneWithPlayer OnDoneWithPlayer;

	UPROPERTY(BlueprintReadWrite)
	int Number;

protected:
	//UPROPERTY(EditDefaultsOnly)
	//class UInputAction* Confirm;
	UPROPERTY(EditDefaultsOnly, Category = "Key Binds")
	class UInputAction* Back;
	UPROPERTY(EditDefaultsOnly, Category = "Key Binds")
	class UInputAction* MoveRightAction;
	UPROPERTY(EditDefaultsOnly, Category = "Key Binds")
	class UInputAction* MoveLeftAction;
	UPROPERTY(EditDefaultsOnly, Category = "Key Binds")
	class UInputAction* MoveUpAction;
	UPROPERTY(EditDefaultsOnly, Category = "Key Binds")
	class UInputAction* MoveDownAction;
};
