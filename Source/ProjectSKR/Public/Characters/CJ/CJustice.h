// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Characters/FightingCharacter.h"
#include "CJustice.generated.h"

UCLASS()
class PROJECTSKR_API ACJustice : public AFightingCharacter
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	ACJustice();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
};
