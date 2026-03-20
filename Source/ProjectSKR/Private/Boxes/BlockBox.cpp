// Fill out your copyright notice in the Description page of Project Settings.


#include "Boxes/BlockBox.h"
#include "Components/BoxComponent.h"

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
}

void ABlockBox::InitializeBox(const FBoxInfo& BoxInfo, AFightingCharacter* FightingCharacter, int IndexInSet, int IndexInInfo, UFightingCharacterDataAsset* DataAsset)
{
	Super::InitializeBox(BoxInfo, FightingCharacter, IndexInSet, IndexInInfo, DataAsset);
	BoxCollider->SetCollisionProfileName(FName("BlockBox"));
	SetActorEnableCollision(true);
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

