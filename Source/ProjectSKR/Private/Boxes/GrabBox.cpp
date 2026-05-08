// Fill out your copyright notice in the Description page of Project Settings.


#include "Boxes/GrabBox.h"


// Sets default values
AGrabBox::AGrabBox()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
}

// Called when the game starts or when spawned
void AGrabBox::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void AGrabBox::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

