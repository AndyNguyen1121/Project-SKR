// Fill out your copyright notice in the Description page of Project Settings.


#include "Camera/CameraManager.h"

#include "GameInstance/FightingGameInstance.h"
#include "Kismet/KismetMathLibrary.h"
#include "ProjectSKR/DebugMacros.h"

// Sets default values
ACameraManager::ACameraManager()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

// Called when the game starts or when spawned
void ACameraManager::BeginPlay()
{
	Super::BeginPlay();

	if (UFightingGameInstance* FightingGameInstance = Cast<UFightingGameInstance>(GetGameInstance()))
	{
		this->Player1 = FightingGameInstance->Player1;
		this->Player2 = FightingGameInstance->Player2;
	}
}

// Called every frame
void ACameraManager::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (!Player1 || !Player2)
	{
		DEBUG_ERR("Uninitialized players in game instance.")

		if (UFightingGameInstance* FightingGameInstance = Cast<UFightingGameInstance>(GetGameInstance()))
		{
			this->Player1 = FightingGameInstance->Player1;
			this->Player2 = FightingGameInstance->Player2;
		}
		return;
	}

	FVector Midpoint = (Player1->GetActorLocation() + Player2->GetActorLocation()) * 0.5f;
	Midpoint.Z = 0;

	FVector FlatBetween = (Player2->GetActorLocation() - Player1->GetActorLocation());
	float FlatBetweenMagnitude = FlatBetween.Size();
	FlatBetween.Normalize();

	if (FlatBetween.IsNearlyZero())
		return;

	float Dot = UKismetMathLibrary::Dot_VectorVector(FlatBetween, GetActorRightVector());
	float CurrentSign = UKismetMathLibrary::SignOfFloat(Dot);

	if (FMath::Abs(Dot) > 0.2f)
	{
		if (LastDotSign != 0 && CurrentSign != LastDotSign)
		{
			bIsFlipped = !bIsFlipped;
		}

		LastDotSign = CurrentSign;
	}

	FVector Side = UKismetMathLibrary::Cross_VectorVector(FlatBetween, FVector::UpVector);
	Side.Normalize();

	if (bIsFlipped)
		Side = -Side;

	float VerticalFOV = FMath::DegreesToRadians(30.f);
	float HalfFOV = VerticalFOV * 0.5f;

	float FOVDistance = (FlatBetweenMagnitude * 0.5f) / FMath::Tan(HalfFOV);
	float TargetDistance = FMath::Clamp(FOVDistance, MinDistance, MaxDistance);
	
	FVector DesiredPosition = Midpoint - Side * TargetDistance;
	DesiredPosition.Z += CameraHeight;

	SetActorLocation(DesiredPosition);


	FVector LookDir = Midpoint - GetActorLocation();
	LookDir.Z = 0.f;

	FRotator BaseRotation = LookDir.Rotation();

	FQuat TiltRotation = FQuat(FRotator(TiltAngle, BaseRotation.Yaw, BaseRotation.Roll));

	
	SetActorRotation(TiltRotation);
	
	
}

