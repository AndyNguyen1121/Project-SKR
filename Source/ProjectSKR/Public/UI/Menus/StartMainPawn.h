// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "Components/ActorComponent.h"
#include "InputActionValue.h"
#include "StartMainPawn.generated.h"

class UInputAction;
//struct FInputActionValue;

DECLARE_DYNAMIC_DELEGATE_OneParam(FOnComplete, FPlatformUserId, PlatformId);
UCLASS(Blueprintable)
class PROJECTSKR_API AStartMainPawn : public APawn
{
	GENERATED_BODY()

public:
	// Sets default values for this pawn's properties
	AStartMainPawn();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	void SetupInputs(class UEnhancedInputComponent* PlayerInput);

	UFUNCTION(BlueprintCallable)
	void HandleConfirm(const FInputActionValue& Value);

	//void HandleConfirm(const FInputActionValue& Value);
public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	void PossessedBy(AController* NewController) override;
	

protected:
	UPROPERTY(BlueprintReadOnly, EditDefaultsOnly)
	class UInputMappingContext* InputMapping;

public:
	UPROPERTY(BlueprintReadOnly)
	FPlatformUserId PlatformID;

	UPROPERTY(BlueprintReadOnly)
	class UFightingGameInstance* Instance;

	UPROPERTY(EditDefaultsOnly)
	TSoftObjectPtr<UWorld> LevelToOpen;

	UPROPERTY(EditAnywhere)
	UInputAction* ConfirmAction;

	FOnComplete OnComplete;

};
