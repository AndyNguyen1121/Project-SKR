// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "UI/UINavigationPawn.h"
#include "RematchPawn.generated.h"

UCLASS(Blueprintable)
class PROJECTSKR_API ARematchPawn : public AUINavigationPawn
{
	GENERATED_BODY()

public:
	// Sets default values for this pawn's properties
	ARematchPawn();

protected:

	void AssignBinds(class UEnhancedInputComponent* PlayerInput) override;
	void ConfirmSelect(const FInputActionValue& Value) override;
	void BackSelect(const FInputActionValue& Value) override;

	void MoveUp(const FInputActionValue& Value);
	void MoveDown(const FInputActionValue& Value);

public:
	UPROPERTY(BlueprintReadWrite)
	class URematchWidget* Rematch;

protected:

	UPROPERTY(EditDefaultsOnly, Category = "Key Binds")
	class UInputAction* MoveUpAction;
	UPROPERTY(EditDefaultsOnly, Category = "Key Binds")
	class UInputAction* MoveDownAction;

};
