// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "Components/ActorComponent.h"
#include "InputActionValue.h"
#include "UI/UINavigationPawn.h"
#include "StartMainPawn.generated.h"

class UInputAction;
//struct FInputActionValue;

DECLARE_DYNAMIC_DELEGATE_TwoParams(FOnComplete, FPlatformUserId, PlatformId, APlayerController*, con);
UCLASS(Blueprintable)
class PROJECTSKR_API AStartMainPawn : public AUINavigationPawn
{
	GENERATED_BODY()

public:
	// Sets default values for this pawn's properties
	AStartMainPawn();

protected:
	void BeginPlay() override;
	virtual void PossessedBy(AController* NewController) override;

	void AssignBinds(class UEnhancedInputComponent* PlayerInput) override;

	void ConfirmSelect(const FInputActionValue& Value) override;
	void BackSelect(const FInputActionValue& Value) override;

	void MoveUp(const FInputActionValue& Value);
	void MoveDown(const FInputActionValue& Value);

	void OnMenuChange(EMenuSatus Status) override;

public:
	void SetMenuRef(class UMainMenu* MainMenu);

protected:
	UPROPERTY(EditAnywhere, Category = "Key Binds")
	class UInputAction* MoveUpAction;
	UPROPERTY(EditAnywhere, Category = "Key Binds")
	class UInputAction* MoveDownAction;
	UPROPERTY(EditAnywhere, Category = "Key Binds")
	class UInputAction* PauseAction;

	class AMenusFightingGameState* menuState;

public:
	UPROPERTY(BlueprintReadOnly)
	FPlatformUserId PlatformID;

	UPROPERTY(BlueprintReadOnly)
	class UFightingGameInstance* Instance;


	UPROPERTY(EditDefaultsOnly)
	TSoftObjectPtr<UWorld> LevelToOpen;

	FOnComplete OnComplete;

	class UMainMenu* mainMenu;

};
