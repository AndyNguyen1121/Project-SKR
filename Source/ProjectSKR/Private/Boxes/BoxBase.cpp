// Fill out your copyright notice in the Description page of Project Settings.


#include "Boxes/BoxBase.h"
#include "Components/BoxComponent.h"
#include "DrawDebugHelpers.h"
#include "Kismet/KismetSystemLibrary.h"
#include "ProjectSKR/DebugMacros.h"


// Sets default values
ABoxBase::ABoxBase()
{
	PrimaryActorTick.bCanEverTick = true;
	bReplicates = true;
	
	BoxCollider = CreateDefaultSubobject<UBoxComponent>(TEXT("BoxCollider"));
	RootComponent = BoxCollider;
}

// Called when the game starts or when spawned
void ABoxBase::BeginPlay()
{
	Super::BeginPlay();
}

// Called every frame
void ABoxBase::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (GetInstigator() && GetInstigator()->HasAuthority())
	{
		FRotator Rotation(GetInstigator()->GetActorRotation());
		Rotation.Yaw = 0;
		UKismetSystemLibrary::DrawDebugBox(GetWorld(), BoxCollider->GetComponentLocation(), BoxCollider->GetScaledBoxExtent(), FColor::Red, Rotation);
	}
}

void ABoxBase::DrawDebug(const FColor& Color)
{
	if (!GetWorld())
		return;

	
}

