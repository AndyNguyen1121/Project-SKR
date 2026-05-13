// Fill out your copyright notice in the Description page of Project Settings.


#include "Boxes/GrabBox.h"

#include "Characters/CharacterActionManager.h"
#include "Characters/CharacterCombatManager.h"
#include "Characters/FightingCharacter.h"
#include "Components/BoxComponent.h"
#include "Game/GameState/FightingGameState.h"
#include "Net/UnrealNetwork.h"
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

void AGrabBox::GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(AGrabBox, bGrabBoxEnabled)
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

	
	if (AGrabBox* GrabBox = Cast<AGrabBox>(OtherActor))
	{
		DEBUG_ERR("Grab")
		FightingCharacterOwner->CachedGameState->Server_ActivateThrowBreaks();
		FightingCharacterOwner->GetCombatManager()->RegisterSuccessfulHit();
		return;
	}
	
	if (AFightingCharacter* EnemyCharacter = Cast<AFightingCharacter>(OtherActor->GetOwner()))
	{
		FightingCharacterOwner->GetCombatManager()->RegisterSuccessfulHit();
		FightingCharacterOwner->GetActionManager()->Server_AttemptToGrab(EnemyCharacter);
	}
}

void AGrabBox::OnRep_GrabBoxEnabled(bool Active)
{
	if (Active)
	{
		BoxCollider->SetCollisionProfileName(FName("GrabBox"));
		Server_ChangeDebugColor(FColor::Magenta);
	}
	else
	{
		BoxCollider->SetCollisionProfileName(FName("NoCollision"));
		Server_ChangeDebugColor(FColor::Orange);
	}
}

void AGrabBox::Server_SetGrabBoxEnabled_Implementation(bool Active)
{
	bGrabBoxEnabled = Active;
	OnRep_GrabBoxEnabled(Active);
}

void AGrabBox::Server_ChangeDebugColor_Implementation(const FColor& Color)
{
	DebugColor = Color;
}

