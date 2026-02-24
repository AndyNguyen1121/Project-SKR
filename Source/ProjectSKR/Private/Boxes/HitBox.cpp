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
}

// Called every frame
void AHitBox::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

