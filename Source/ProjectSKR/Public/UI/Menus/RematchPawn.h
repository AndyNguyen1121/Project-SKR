// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "RematchPawn.generated.h"

UCLASS()
class PROJECTSKR_API ARematchPawn : public APawn
{
	GENERATED_BODY()

public:
	// Sets default values for this pawn's properties
	ARematchPawn();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void PossessedBy(AController* NewController) override;

protected:
	UPROPERTY(BlueprintReadOnly, EditDefaultsOnly)
	class UInputMappingContext* InputMapping;

public:
	UPROPERTY(BlueprintReadWrite)
	class URematchWidget* Rematch;

	UPROPERTY(BlueprintReadOnly)
	APlayerController* PlayerController;
};
