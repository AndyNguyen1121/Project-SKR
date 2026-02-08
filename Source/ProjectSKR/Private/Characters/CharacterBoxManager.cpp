// Fill out your copyright notice in the Description page of Project Settings.


#include "Characters/CharacterBoxManager.h"
#include "Boxes/BoxBase.h"
#include "Characters/FightingCharacter.h"
#include "ProjectSKR/DebugMacros.h"


// Sets default values for this component's properties
UCharacterBoxManager::UCharacterBoxManager()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	if (AFightingCharacter* Character = Cast<AFightingCharacter>(GetOwner()))
	{
		FightingCharacter = Character;
	}
	else
	{
		DEBUG_ERR("No fighting character found for InputManager.")
	}
}


// Called when the game starts
void UCharacterBoxManager::BeginPlay()
{
	Super::BeginPlay();

	
	if (GetOwner()->HasAuthority())
	{
		Server_SpawnBox();
	}
}


// Called every frame
void UCharacterBoxManager::TickComponent(float DeltaTime, ELevelTick TickType,
                                         FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	
}

void UCharacterBoxManager::Server_SpawnBox_Implementation()
{
	if (!GetOwner()->HasAuthority())
		return;

	FName BoneName("Hand_L");
	ABoxBase* Box = Cast<ABoxBase>(GetWorld()->SpawnActor(HitBox));
	Box->BoneName = BoneName;
	Box->SetInstigator(FightingCharacter);
	FAttachmentTransformRules Rules(EAttachmentRule::SnapToTarget, EAttachmentRule::SnapToTarget, EAttachmentRule::KeepWorld, true);
	Box->AttachToComponent(FightingCharacter->GetMesh(), Rules, BoneName);

	DEBUG_ERR(GetOwner()->GetName())
}

