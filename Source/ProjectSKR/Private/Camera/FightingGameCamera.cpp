// Fill out your copyright notice in the Description page of Project Settings.


#include "Camera/FightingGameCamera.h"

#include "Camera/CameraComponent.h"
#include "GameInstance/FightingGameInstance.h"
#include "GameMode/FightingGameMode.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetMathLibrary.h"
#include "ProjectSKR/DebugMacros.h"

AFightingGameCamera* AFightingGameCamera::MainCamera = nullptr;

// Sets default values
AFightingGameCamera::AFightingGameCamera()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));


}

// Called when the game starts or when spawned
void AFightingGameCamera::BeginPlay()
{
	Super::BeginPlay();

	if (UGameplayStatics::GetPlayerController(GetWorld(), 0))
	{
		UGameplayStatics::GetPlayerController(GetWorld(), 0)->SetViewTargetWithBlend(this);
	}
	
	if (!MainCamera)
	{
		MainCamera = this;
	}
	else
	{
		DEBUG_ERR("There is more than one FightingCameraManager in the level");
	}
	
}

// Called every frame
void AFightingGameCamera::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	// inefficient change later
	if (!Player1 || !Player2)
	{
		if (AFightingGameMode* FightingGameMode = Cast<AFightingGameMode>(UGameplayStatics::GetGameMode(this)))
		{
			this->Player1 = FightingGameMode->Player1;
			this->Player2 = FightingGameMode->Player2;
		}
		else
		{
			DEBUG_ERR("Uninitialized players in game instance.")
			return;
		}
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

	float FOVDistance = (FlatBetweenMagnitude * ZoomSpeed) / FMath::Tan(HalfFOV);
	float TargetDistance = FMath::Clamp(FOVDistance, MinDistance, MaxDistance);
	
	FVector DesiredPosition = Midpoint - Side * TargetDistance;
	DesiredPosition.Z += CameraHeight;

	FVector BlendedPosition = UKismetMathLibrary::VInterpTo_Constant(GetActorLocation(), DesiredPosition, GetWorld()->GetDeltaSeconds(), ZoomInBlendAmount);
	SetActorLocation(BlendedPosition);
	
	FVector LookDir = Midpoint - GetActorLocation();
	LookDir.Z = 0.f;

	FRotator BaseRotation = LookDir.Rotation();

	FRotator TiltRotation = FRotator(TiltAngle, BaseRotation.Yaw, BaseRotation.Roll);

	//FQuat BlendedRotation = UKismetMathLibrary::Quat_Slerp()

	FRotator BlendedRotation = UKismetMathLibrary::RInterpTo_Constant(GetActorRotation(), TiltRotation, GetWorld()->GetDeltaSeconds(), RotateBlendAmount);
	SetActorRotation(BlendedRotation);
}


