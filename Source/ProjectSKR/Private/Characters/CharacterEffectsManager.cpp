// Fill out your copyright notice in the Description page of Project Settings.


#include "Characters/CharacterEffectsManager.h"

#include "NiagaraFunctionLibrary.h"
#include "Characters/FightingCharacter.h"
#include "ProjectSKR/DebugMacros.h"


// Sets default values for this component's properties
UCharacterEffectsManager::UCharacterEffectsManager()
{
	PrimaryComponentTick.bCanEverTick = true;
}


// Called when the game starts
void UCharacterEffectsManager::BeginPlay()
{
	Super::BeginPlay();

	if (AFightingCharacter* Character = Cast<AFightingCharacter>(GetOwner()))
	{
		FightingCharacterOwner = Character;
	}
	else
	{
		DEBUG_ERR("No fighting character found for CombatManager.")
	}
}


// Called every frame
void UCharacterEffectsManager::TickComponent(float DeltaTime, ELevelTick TickType,
                                             FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
}

void UCharacterEffectsManager::Multicast_PlayHitEffect_Implementation(FVector Location, FRotator Rotation)
{
	FRotator BlendedRotation = Rotation;
	BlendedRotation.Yaw = FightingCharacterOwner->GetActorRotation().Yaw;
	BlendedRotation.Pitch = -BlendedRotation.Pitch;
	
	UNiagaraFunctionLibrary::SpawnSystemAtLocation(
		GetWorld(),
		HitEffect,
		Location,
		BlendedRotation);
}

void UCharacterEffectsManager::Server_PlayHitEffect_Implementation(FVector Location, FRotator Rotation)
{
	if (!IsValid(FightingCharacterOwner) && HitEffect)
		return;

	Multicast_PlayHitEffect(Location, Rotation);
}

