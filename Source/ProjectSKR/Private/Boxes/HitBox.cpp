// Fill out your copyright notice in the Description page of Project Settings.


#include "Boxes/HitBox.h"


// Sets default values
AHitBox::AHitBox()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	DebugColor = FColor::Red;
}

// Called when the game starts or when spawned
void AHitBox::BeginPlay()
{
	Super::BeginPlay();
	
}

void AHitBox::DrawDebugBoxes(FColor Color)
{
	Super::DrawDebugBoxes(Color);

	// If edited in Unreal's editor, update the box's size and position 
#if WITH_EDITOR
	if (GetInstigator() && CurrentDataAsset && LastBoneOffset != CurrentDataAsset->HitBoxSets[0].IndividualBoxes[HitBoxIndex].LocalOffset)
	{
		FVector AdjustedOffset(FVector::Zero());
		FVector LocalOffset = CurrentDataAsset->HitBoxSets[0].IndividualBoxes[HitBoxIndex].LocalOffset;
		if (CurrentDataAsset->HitBoxSets[0].IndividualBoxes[HitBoxIndex].LocalOffset.IsNearlyZero()) 
		{
			AdjustedOffset = FVector(0.001f, 0.001f, 0.001f);
		}

		APawn* InstigatorPawn = GetInstigator();
		AdjustedOffset = InstigatorPawn->GetActorForwardVector() * LocalOffset.X;
		AdjustedOffset += InstigatorPawn->GetActorRightVector() * LocalOffset.Y;
		AdjustedOffset += InstigatorPawn->GetActorUpVector() * LocalOffset.Z;
		
		SetActorRelativeLocation(FVector::Zero());
		AddActorWorldOffset(AdjustedOffset);
		LastBoneOffset = CurrentDataAsset->HitBoxSets[0].IndividualBoxes[HitBoxIndex].LocalOffset;
	}

	if (CurrentDataAsset && BoxExtents != CurrentDataAsset->HitBoxSets[0].IndividualBoxes[HitBoxIndex].BoxSize)
	{
		SetBoxSize(CurrentDataAsset->HitBoxSets[0].IndividualBoxes[HitBoxIndex].BoxSize);
	}
#endif
}

// Called every frame
void AHitBox::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

