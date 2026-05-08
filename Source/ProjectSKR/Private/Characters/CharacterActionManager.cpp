// Fill out your copyright notice in the Description page of Project Settings.


#include "Characters/CharacterActionManager.h"

#include "Characters/FightingCharacter.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Net/UnrealNetwork.h"
#include "ProjectSKR/DebugMacros.h"


// Sets default values for this component's properties
UCharacterActionManager::UCharacterActionManager()
{
	PrimaryComponentTick.bCanEverTick = true;
	SetIsReplicated(true);
}

void UCharacterActionManager::BeginPlay()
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

void UCharacterActionManager::TickComponent(float DeltaTime, ELevelTick TickType,
                                            FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	if (bIsGrabbed && GrabbedByCharacter)
	{
		USkeletalMeshComponent* EnemyMesh = GrabbedByCharacter->GetMesh();
		if (EnemyMesh && EnemyMesh->DoesSocketExist(FName("Hand_L")))
		{
			FTransform BoneTransform = EnemyMesh->GetSocketTransform(FName("Hand_L"), RTS_World);
			FightingCharacterOwner->SetActorLocation(BoneTransform.GetLocation());
		}
	}

		
}

void UCharacterActionManager::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(UCharacterActionManager, bIsGrabbed)
	DOREPLIFETIME(UCharacterActionManager, GrabbedByCharacter)
}

void UCharacterActionManager::InitiateGrab(AFightingCharacter* Enemy)
{
	//Server_TryInitiateGrab()
}

void UCharacterActionManager::Server_TryInitiateGrab_Implementation(AFightingCharacter* Enemy)
{
	if (!Enemy || !FightingCharacterOwner)
		return;

	Enemy->SetCameraTrackingActive(false);
	FightingCharacterOwner->SetCameraTrackingActive(false);

	Enemy->GetCharacterMovement()->DisableMovement();
	FightingCharacterOwner->GetCharacterMovement()->DisableMovement();

	Enemy->bIsPushBoxActive = false;
	FightingCharacterOwner->bIsPushBoxActive = false;

	Enemy->GetActionManager()->bIsGrabbed = true;
	Enemy->GetActionManager()->GrabbedByCharacter = FightingCharacterOwner;
	
}




