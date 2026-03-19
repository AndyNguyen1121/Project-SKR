// Fill out your copyright notice in the Description page of Project Settings.


#include "Characters/Zura/Zurameis.h"


// Sets default values
AZurameis::AZurameis()
{
	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
}

// Called when the game starts or when spawned
void AZurameis::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void AZurameis::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

// Called to bind functionality to input
void AZurameis::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
}

