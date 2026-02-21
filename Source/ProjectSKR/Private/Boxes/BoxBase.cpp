// Fill out your copyright notice in the Description page of Project Settings.


#include "Boxes/BoxBase.h"
#include "Components/BoxComponent.h"
#include "DrawDebugHelpers.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Net/UnrealNetwork.h"
#include "ProjectSKR/DebugMacros.h"


// Sets default values
ABoxBase::ABoxBase()
{
	PrimaryActorTick.bCanEverTick = true;
	bReplicates = true;

	bReplicates = true;
	SetReplicateMovement(true);
	
	BoxCollider = CreateDefaultSubobject<UBoxComponent>(TEXT("BoxCollider"));
	RootComponent = BoxCollider;
}

// Called when the game starts or when spawned
void ABoxBase::BeginPlay()
{
	Super::BeginPlay();
}

void ABoxBase::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(ABoxBase, BoxExtents);
}

// Called every frame
void ABoxBase::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (GetInstigator())
	{
		SetActorRotation(GetInstigator()->GetActorForwardVector().Rotation());
		if (!HasAuthority())
		{
			UKismetSystemLibrary::DrawDebugBox(GetWorld(), BoxCollider->GetComponentLocation(), BoxCollider->GetScaledBoxExtent(), FColor::Red, GetActorRotation());
		}
		else
		{
			UKismetSystemLibrary::DrawDebugBox(GetWorld(), BoxCollider->GetComponentLocation(), BoxCollider->GetScaledBoxExtent(), FColor::Green, GetActorRotation());
		}
	}

	if (CurrentDataAsset && LastBoneOffset != CurrentDataAsset->HurtBoxSets[0].IndividualBoxes[HurtBoxIndex].LocalOffset)
	{
		FVector AdjustedOffset = CurrentDataAsset->HurtBoxSets[0].IndividualBoxes[HurtBoxIndex].LocalOffset;
		if (AdjustedOffset.IsNearlyZero()) 
		{
			AdjustedOffset = FVector(0.001f, 0.001f, 0.001f);
		}
		SetActorRelativeLocation(FVector::Zero());
		AddActorWorldOffset(CurrentDataAsset->HurtBoxSets[0].IndividualBoxes[HurtBoxIndex].LocalOffset);
		LastBoneOffset = CurrentDataAsset->HurtBoxSets[0].IndividualBoxes[HurtBoxIndex].LocalOffset;
	}

	if (CurrentDataAsset && BoxExtents != CurrentDataAsset->HurtBoxSets[0].IndividualBoxes[HurtBoxIndex].BoxSize)
	{
		SetBoxSize(CurrentDataAsset->HurtBoxSets[0].IndividualBoxes[HurtBoxIndex].BoxSize);
	}
}


void ABoxBase::SetBoxSize_Implementation(FVector Size)
{
	BoxExtents = Size;
	OnRep_BoxExtents();
}

void ABoxBase::OnRep_BoxExtents()
{
	BoxCollider->SetBoxExtent(BoxExtents);
}

void ABoxBase::Server_DrawDebug_Implementation(const FColor& Color)
{
	Multicast_DrawDebug(FColor::Red);
}

void ABoxBase::Multicast_DrawDebug_Implementation(const FColor& Color)
{
	if (!GetInstigator())
		return;
	
	UKismetSystemLibrary::DrawDebugBox(GetWorld(), BoxCollider->GetComponentLocation(), BoxCollider->GetScaledBoxExtent(), FColor::Red, GetActorRotation());
}

