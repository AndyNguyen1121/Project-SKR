// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "EnhancedInputSubsystems.h"
#include "EnhancedInputComponent.h"
#include "Kismet/GameplayStatics.h"
#include "UINavigationPawn.generated.h"

UCLASS()
class PROJECTSKR_API AUINavigationPawn : public APawn
{
	GENERATED_BODY()

public:
	// Sets default values for this pawn's properties
	AUINavigationPawn();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;
public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void PossessedBy(AController* NewController) override;

protected:
	virtual void AssignBinds(class UEnhancedInputComponent* PlayerInput);

	UFUNCTION(BlueprintCallable)
	virtual void ConfirmSelect(const FInputActionValue& Value);
	UFUNCTION(BlueprintCallable)
	virtual void BackSelect(const FInputActionValue& Value);

protected:
	UPROPERTY(BlueprintReadOnly, EditDefaultsOnly)
	class UInputMappingContext* InputMapping;

	UPROPERTY(BlueprintReadOnly)
	APlayerController* PlayerController;

	UPROPERTY(EditDefaultsOnly, Category = "Key Binds")
	class UInputAction* ConfirmAction;
	UPROPERTY(EditDefaultsOnly, Category = "Key Binds")
	class UInputAction* BackAction;

	UPROPERTY(EditDefaultsOnly, Category = "Levels To Open")
	TSoftObjectPtr<UWorld> PreviousLevel;
};
