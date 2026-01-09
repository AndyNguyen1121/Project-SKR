// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "CameraManager.generated.h"

UCLASS()
class PROJECTSKR_API ACameraManager : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ACameraManager();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	UPROPERTY(EditAnywhere)
	float MinDistance = 600.f;

	UPROPERTY(EditAnywhere)
	float MaxDistance = 1000.f;
	
	UPROPERTY(EditAnywhere)
	float TiltAngle = 10.f;

	UPROPERTY(EditAnywhere)
	float CameraHeight = 200.f;

	UPROPERTY(EditAnywhere)
	AActor* Player1;

	UPROPERTY(EditAnywhere)
	AActor* Player2;

private:
	float LastDotSign = 1;
	bool bIsFlipped;

	FVector Velocity;
	FRotator TargetRotation;
	
};
