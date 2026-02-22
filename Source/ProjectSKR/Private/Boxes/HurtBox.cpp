// Fill out your copyright notice in the Description page of Project Settings.


#include "Boxes/HurtBox.h"

#include "ProjectSKR/DebugMacros.h"


// Sets default values
AHurtBox::AHurtBox()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	DebugColor = FColor::Green;
}

// Called when the game starts or when spawned
void AHurtBox::BeginPlay()
{
	Super::BeginPlay();
	
}

void AHurtBox::DrawDebugBoxes(FColor Color)
{
	Super::DrawDebugBoxes(Color);

// If edited in Unreal's editor, update the box's size and position 
#if WITH_EDITOR
	if (CurrentDataAsset && LastBoneOffset != CurrentDataAsset->HurtBoxSets[0].IndividualBoxes[HurtBoxIndex].LocalOffset)
	{
		FVector AdjustedOffset(FVector::Zero());
		FVector LocalOffset = CurrentDataAsset->HurtBoxSets[0].IndividualBoxes[HurtBoxIndex].LocalOffset;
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

	if (CurrentDataAsset && BoxExtents != CurrentDataAsset->HurtBoxSets[0].IndividualBoxes[HurtBoxIndex].BoxSize)
	{
		SetBoxSize(CurrentDataAsset->HurtBoxSets[0].IndividualBoxes[HurtBoxIndex].BoxSize);
	}
#endif
}

// Called every frame
void AHurtBox::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

