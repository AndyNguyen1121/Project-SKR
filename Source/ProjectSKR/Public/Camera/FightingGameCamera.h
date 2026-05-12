// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "FightingGameCamera.generated.h"

class UCameraComponent;

UCLASS()
class PROJECTSKR_API AFightingGameCamera : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AFightingGameCamera();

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
	float ZoomSpeed = 0.25f;

	UPROPERTY(EditAnywhere)
	float ZoomInBlendAmount = 200.f;

	UPROPERTY(EditAnywhere)
	float RotateBlendAmount = 200.f;
	
	UPROPERTY(EditAnywhere)
	APawn* Player1;

	UPROPERTY(EditAnywhere)
	APawn* Player2;

	UPROPERTY(EditAnywhere)
	bool bActive;

private:
	float LastDotSign = 1;
	bool bIsFlipped;

	FVector Velocity;
	FRotator TargetRotation;
	
	UPROPERTY(VisibleAnywhere, Instanced, Category="StaticMeshObject")
	UCameraComponent* Camera;
	
	bool bCameraViewSet;

	void SetPositionImmediately();

};
