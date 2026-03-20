// Fill out your copyright notice in the Description page of Project Settings.


#include "Boxes/HurtBox.h"
#include "Components/BoxComponent.h"
#include "ProjectSKR/DebugMacros.h"


// Sets default values
AHurtBox::AHurtBox()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	DebugColor = FColor::Green;
}

void AHurtBox::InitializeBox(const FBoxInfo& BoxInfo, AFightingCharacter* FightingCharacter, int IndexInSet, int IndexInInfo, UFightingCharacterDataAsset* DataAsset)
{
	Super::InitializeBox(BoxInfo, FightingCharacter, IndexInSet, IndexInInfo, DataAsset);
	BoxCollider->SetCollisionProfileName(FName("HurtBox"));
	SetActorEnableCollision(true);
}

// Called when the game starts or when spawned
void AHurtBox::BeginPlay()
{
	Super::BeginPlay();
}

void AHurtBox::DrawDebugBoxes(FColor Color)
{
	Super::DrawDebugBoxes(Color);
	
}

// Called every frame
void AHurtBox::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

