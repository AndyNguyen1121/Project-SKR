// Fill out your copyright notice in the Description page of Project Settings.


#include "Boxes/BlockBox.h"


// Sets default values
ABlockBox::ABlockBox()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	DebugColor = FColor::Blue;
}

void ABlockBox::DrawDebugBoxes(FColor Color)
{
	Super::DrawDebugBoxes(Color);

	// If edited in Unreal's editor, update the box's size and position 
#if WITH_EDITOR
	if (CurrentDataAsset && LastBoneOffset != CurrentDataAsset->BlockBoxSets[0].IndividualBoxes[BlockBoxIndex].LocalOffset)
	{
		FVector AdjustedOffset(FVector::Zero());
		FVector LocalOffset = CurrentDataAsset->BlockBoxSets[0].IndividualBoxes[BlockBoxIndex].LocalOffset;
		if (AdjustedOffset.IsNearlyZero()) 
		{
			AdjustedOffset = FVector(0.001f, 0.001f, 0.001f);
		}
		APawn* InstigatorPawn = GetInstigator();
		AdjustedOffset = InstigatorPawn->GetActorForwardVector() * LocalOffset.X;
		AdjustedOffset += InstigatorPawn->GetActorRightVector() * LocalOffset.Y;
		AdjustedOffset += InstigatorPawn->GetActorUpVector() * LocalOffset.Z;
		
		SetActorRelativeLocation(FVector::Zero());
		AddActorWorldOffset(AdjustedOffset);
		LastBoneOffset = LocalOffset;
	}

	if (CurrentDataAsset && BoxExtents != CurrentDataAsset->BlockBoxSets[0].IndividualBoxes[BlockBoxIndex].BoxSize)
	{
		SetBoxSize(CurrentDataAsset->BlockBoxSets[0].IndividualBoxes[BlockBoxIndex].BoxSize);
	}
#endif
}

// Called when the game starts or when spawned
void ABlockBox::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void ABlockBox::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

