// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UI/UINavigationPawn.h"
#include "PauseWidgetNav.generated.h"

/**
 * 
 */
UCLASS()
class PROJECTSKR_API APauseWidgetNav : public AUINavigationPawn
{
	GENERATED_BODY()
	
public:
	APauseWidgetNav();

protected:
	void AssignBinds(class UEnhancedInputComponent* PlayerInput) override;

	void ConfirmSelect(const FInputActionValue& Value) override;
	void BackSelect(const FInputActionValue& Value) override;

	void MoveUp(const FInputActionValue& Value);
	void MoveDown(const FInputActionValue& Value);
	void Unpause(const FInputActionValue& Value);

public:
	void ResumeFromOther();
protected:
	UPROPERTY(EditDefaultsOnly, Category = "Key Binds")
	UInputAction* MoveUpAction;
	UPROPERTY(EditDefaultsOnly, Category = "Key Binds")
	UInputAction* MoveDownAction;
	UPROPERTY(EditDefaultsOnly, Category = "Key Binds")
	UInputAction* PauseAction;

public:
	class UPauseMenu* PauseWidget;
};
