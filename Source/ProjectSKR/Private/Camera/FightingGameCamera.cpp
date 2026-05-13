// Fill out your copyright notice in the Description page of Project Settings.


#include "Camera/FightingGameCamera.h"
#include "Camera/CameraComponent.h"
#include "Game/GameState/FightingGameState.h"
#include "Kismet/KismetMathLibrary.h"
#include "Characters/FightingCharacter.h"

// Sets default values
AFightingGameCamera::AFightingGameCamera()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
	SetRootComponent(Camera);
	bActive = true;
}

// Called when the game starts or when spawned
void AFightingGameCamera::BeginPlay()
{
	Super::BeginPlay();
	APlayerController* PC = GetWorld()->GetFirstPlayerController();
	if (IsValid(PC))
	{
		PC->SetViewTargetWithBlend(this);
		bCameraViewSet = true;
	}
}


// Called every frame
void AFightingGameCamera::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	if (!Player1 || !Player2)
	{
		AFightingGameState* FS = GetWorld()->GetGameState<AFightingGameState>();
		if (!FS) return;

		Player1 = FS->GetPlayerOne();
		Player2 = FS->GetPlayerTwo();
		

		if (!Player1 || !Player2)
		{
			return;
		}

		SetPositionImmediately();
	}

	if (!bActive)
		return;
	
	FVector Midpoint = (Player1->GetActorLocation() + Player2->GetActorLocation()) * 0.5f;
	Midpoint.Z = 0;

	FVector FlatBetween = (Player2->GetActorLocation() - Player1->GetActorLocation());
	FlatBetween.Z = 0;
	float FlatBetweenMagnitude = FlatBetween.Size();
	FlatBetween.Normalize();

	if (FlatBetweenMagnitude < 0.2f)
		return;

	float Dot = UKismetMathLibrary::Dot_VectorVector(FlatBetween, GetActorRightVector());
	float CurrentSign = UKismetMathLibrary::SignOfFloat(Dot);
	
	if (FMath::Abs(Dot) > 0.1f)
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

	float VerticalFOV = FMath::DegreesToRadians(Camera->FieldOfView / 2);
	float HalfFOV = VerticalFOV * 0.5f;

	float FOVDistance = (FlatBetweenMagnitude * ZoomSpeed) / FMath::Tan(HalfFOV);
	float TargetDistance = FMath::Clamp(FOVDistance, MinDistance, MaxDistance);

	float HighestPlayerHeight = Player1->GetActorLocation().Z > Player2->GetActorLocation().Z ? Player1->GetActorLocation().Z : Player2->GetActorLocation().Z;
	FVector DesiredPosition = Midpoint - Side * TargetDistance;
	DesiredPosition.Z += CameraHeight + (HighestPlayerHeight * 0.5f);

	FVector BlendedPosition = UKismetMathLibrary::VInterpTo_Constant(GetActorLocation(), DesiredPosition, GetWorld()->GetDeltaSeconds(), ZoomInBlendAmount);
	SetActorLocation(BlendedPosition);
	
	FVector LookDir = Midpoint - GetActorLocation();
	LookDir.Z = 0.f;

	FRotator BaseRotation = LookDir.Rotation();
	FRotator TiltRotation = FRotator(TiltAngle, BaseRotation.Yaw, BaseRotation.Roll);
	FRotator BlendedRotation = UKismetMathLibrary::RInterpTo_Constant(GetActorRotation(), TiltRotation, GetWorld()->GetDeltaSeconds(), RotateBlendAmount);
	SetActorRotation(BlendedRotation);
}

void AFightingGameCamera::SetPositionImmediately()
{
	if (!bActive)
		return;
	
	FVector Midpoint = (Player1->GetActorLocation() + Player2->GetActorLocation()) * 0.5f;
	Midpoint.Z = 0;

	FVector FlatBetween = (Player2->GetActorLocation() - Player1->GetActorLocation());
	FlatBetween.Z = 0;
	float FlatBetweenMagnitude = FlatBetween.Size();
	FlatBetween.Normalize();

	if (FlatBetweenMagnitude < 0.2f)
		return;

	float Dot = UKismetMathLibrary::Dot_VectorVector(FlatBetween, GetActorRightVector());
	float CurrentSign = UKismetMathLibrary::SignOfFloat(Dot);
	
	if (FMath::Abs(Dot) > 0.1f)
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

	float VerticalFOV = FMath::DegreesToRadians(Camera->FieldOfView / 2);
	float HalfFOV = VerticalFOV * 0.5f;

	float FOVDistance = (FlatBetweenMagnitude * ZoomSpeed) / FMath::Tan(HalfFOV);
	float TargetDistance = FMath::Clamp(FOVDistance, MinDistance, MaxDistance);

	float HighestPlayerHeight = Player1->GetActorLocation().Z > Player2->GetActorLocation().Z ? Player1->GetActorLocation().Z : Player2->GetActorLocation().Z;
	FVector DesiredPosition = Midpoint - Side * TargetDistance;
	DesiredPosition.Z += CameraHeight + (HighestPlayerHeight * 0.5f);

	SetActorLocation(DesiredPosition);
	
	FVector LookDir = Midpoint - GetActorLocation();
	LookDir.Z = 0.f;

	FRotator BaseRotation = LookDir.Rotation();
	FRotator TiltRotation = FRotator(TiltAngle, BaseRotation.Yaw, BaseRotation.Roll);

	SetActorRotation(TiltRotation);
}




