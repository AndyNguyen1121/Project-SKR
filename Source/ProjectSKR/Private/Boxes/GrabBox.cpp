// Fill out your copyright notice in the Description page of Project Settings.


#include "Boxes/GrabBox.h"

#include "Characters/CharacterCombatManager.h"
#include "Characters/FightingCharacter.h"
#include "Components/BoxComponent.h"
#include "ProjectSKR/DebugMacros.h"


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
	BoxCollider->OnComponentBeginOverlap.AddDynamic(this, &AGrabBox::OnBoxOverlap);
}

// Called every frame
void AGrabBox::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void AGrabBox::OnBoxOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if ((GetInstigator() == OtherActor->GetInstigator())
		|| !IsValid(FightingCharacterOwner)
		|| FightingCharacterOwner->GetCombatManager()->bHitOpponent
		|| !FightingCharacterOwner->IsLocallyControlled()
		|| !CurrentDataAsset)
		return;

	DEBUG_ERR("Collided")
	
}

void AGrabBox::EnableGrabBox()
{
	bGrabBoxEnabled = true;
	BoxCollider->SetCollisionProfileName(FName("GrabBox"));
	if (!HasAuthority())
	{
		Server_ChangeDebugColor(FColor::Green);
				DEBUG_ERR("enabled")

	}
}

void AGrabBox::DisableGrabBox()
{
	bGrabBoxEnabled = false;
	BoxCollider->SetCollisionProfileName(FName("NoCollision"));
	if (!HasAuthority())
	{
		Server_ChangeDebugColor(FColor::Orange);
		DEBUG_ERR("Disabled")
	}
}

void AGrabBox::Server_ChangeDebugColor_Implementation(const FColor& Color)
{
	DebugColor = Color;
}

