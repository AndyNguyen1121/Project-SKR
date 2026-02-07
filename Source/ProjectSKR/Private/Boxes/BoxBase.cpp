// Fill out your copyright notice in the Description page of Project Settings.


#include "Boxes/BoxBase.h"
#include "Components/BoxComponent.h"
#include "DrawDebugHelpers.h"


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

	if (GetInstigator())
		if (GetInstigator()->HasAuthority())
			DrawDebug(FColor::Red);
}

void ABoxBase::DrawDebug(const FColor& Color)
{
	if (!GetWorld())
		return;

	DrawDebugBox(GetWorld(), GetActorLocation(), BoxCollider->GetScaledBoxExtent(), Color);
}

