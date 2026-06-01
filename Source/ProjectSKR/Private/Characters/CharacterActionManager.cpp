// Fill out your copyright notice in the Description page of Project Settings.


#include "Characters/CharacterActionManager.h"

#include "Characters/CharacterCombatManager.h"
#include "Characters/CharacterInputManager.h"
#include "Characters/FightingCharacter.h"
#include "DataAssets/GrabReactDataAsset.h"
#include "Game/GameState/FightingGameState.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Net/UnrealNetwork.h"
#include "Projectiles/Projectile.h"
#include "ProjectSKR/DebugMacros.h"
#include "StateMachine/Character/CharacterStateMachineManager.h"
#include "Structs/CharacterGrabReaction.h"


// Sets default values for this component's properties
UCharacterActionManager::UCharacterActionManager()
{
	PrimaryComponentTick.bCanEverTick = true;
	SetIsReplicatedByDefault(true);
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

	if (bIsGrabbed && GrabbedByCharacter && CurrentGrabReaction)
	{
		USkeletalMeshComponent* EnemyMesh = GrabbedByCharacter->GetMesh();
		if (EnemyMesh && EnemyMesh->DoesSocketExist(CurrentGrabReaction->AttachmentBone))
		{
			FTransform BoneTransform = EnemyMesh->GetSocketTransform(CurrentGrabReaction->AttachmentBone, RTS_World);
			FVector Offset = CurrentGrabReaction->GrabBoneOffset;
			FVector FinalizedLocation = GrabbedByCharacter->GetActorForwardVector() * Offset.X;
			FinalizedLocation += GrabbedByCharacter->GetActorRightVector() * Offset.Y;
			FinalizedLocation += GrabbedByCharacter->GetActorUpVector() * Offset.Z;
			FinalizedLocation += BoneTransform.GetLocation();
			FightingCharacterOwner->SetActorLocation(FinalizedLocation);
			FightingCharacterOwner->SetActorRotation(NewRotation);
		}

		if (FightingCharacterOwner->IsLocallyControlled() && FramesSinceGrabbed < 10)
		{
			if (FightingCharacterOwner->GetInputManager()->CheckIfInputExists(EInputType::EIT_Grab, 5))
			{
				Server_TryActivateThrowBreak();
			}
		}

		if (FightingCharacterOwner->HasAuthority() && FramesSinceGrabbed < 10)
		{
			FramesSinceGrabbed++;
		}
	}

		
}

void UCharacterActionManager::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(UCharacterActionManager, bIsGrabbed)
	DOREPLIFETIME(UCharacterActionManager, GrabbedByCharacter)
	//DOREPLIFETIME(UCharacterActionManager, TestReaction)
	DOREPLIFETIME(UCharacterActionManager, NewRotation)
	DOREPLIFETIME(UCharacterActionManager, FramesSinceGrabbed)
}

#pragma region Grabbing

void UCharacterActionManager::ActivateThrowBreak()
{
	Server_ReleaseFromGrab();
	FVector ThrowBreakDistance = -FightingCharacterOwner->GetDirectionToEnemy() * 3000;
	FightingCharacterOwner->GetCombatManager()->ActivateAttackMovement(ThrowBreakDistance, true);
}

void UCharacterActionManager::OnRep_IsGrabbed(bool Grabbed)
{
	if (bIsGrabbed)
	{
		if (FightingCharacterOwner->GetEnemy()->Name == ECharacterName::ECN_Zurameis)
		{
			FightingCharacterOwner->GetStateMachineManager()->SwitchState(ZuraGrabReaction);
			CurrentGrabReaction = ZuraGrabReaction;
		}
		else
		{
			FightingCharacterOwner->GetStateMachineManager()->SwitchState(CJGrabReaction);
			CurrentGrabReaction = CJGrabReaction;
		}
	}
}

void UCharacterActionManager::Server_TryActivateThrowBreak_Implementation()
{
	FightingCharacterOwner->CachedGameState->Server_ActivateThrowBreaks();
}

void UCharacterActionManager::Server_AttemptToGrab_Implementation(AFightingCharacter* Enemy)
{
	if (!Enemy)
		return;

	if (Enemy->GetCombatManager()->CurrentStunDuration > 0 || Enemy->GetCombatManager()->bIsKnockedDown)
		return;
	
	Server_InitiateGrab();
	Enemy->GetActionManager()->Server_GetGrabbed(FightingCharacterOwner);
}

void UCharacterActionManager::Server_ReleaseFromGrab_Implementation()
{
	GrabbedByCharacter = nullptr;
	bIsGrabbed = false;
	FightingCharacterOwner->Client_SetCameraTrackingActive(true);
	FightingCharacterOwner->GetCharacterMovement()->SetMovementMode(MOVE_Walking);
	FightingCharacterOwner->bIsPushBoxActive = true;
}

void UCharacterActionManager::Server_InitiateGrab_Implementation()
{
	if (!FightingCharacterOwner)
		return;
	
	FightingCharacterOwner->Client_SetCameraTrackingActive(false);
	FightingCharacterOwner->GetCharacterMovement()->DisableMovement();
	FightingCharacterOwner->bIsPushBoxActive = false;
	
	// Attacker
	FightingCharacterOwner->GetStateMachineManager()->Client_SwitchState(FightingCharacterOwner->GetStateMachineManager()->GrabAttackDataAsset);
	FightingCharacterOwner->GetCombatManager()->bCanRotate = false;
	OnRep_IsGrabbed(false);
}

void UCharacterActionManager::Server_GetGrabbed_Implementation(AFightingCharacter* Grabber)
{
	if (!Grabber || !FightingCharacterOwner)
		return;

	DEBUG_ERR("Get grabbed")
	FightingCharacterOwner->GetCombatManager()->bCanRotate = false;
	FightingCharacterOwner->Client_SetCameraTrackingActive(false);
	FightingCharacterOwner->GetCharacterMovement()->DisableMovement();
	FightingCharacterOwner->bIsPushBoxActive = false;
	bIsGrabbed = true;

	UGrabReactDataAsset* GrabAsset;

	if (FightingCharacterOwner->GetEnemy()->Name == ECharacterName::ECN_Zurameis)
	{
		FightingCharacterOwner->GetStateMachineManager()->SwitchState(ZuraGrabReaction);
		GrabAsset = ZuraGrabReaction;
	}
	else
	{
		FightingCharacterOwner->GetStateMachineManager()->SwitchState(CJGrabReaction);
		GrabAsset = CJGrabReaction;
	}

	if (GrabAsset)
	{
		GrabbedByCharacter = Grabber;
		FramesSinceGrabbed = 0;
		FightingCharacterOwner->RotateTowardsEnemy();
		NewRotation = FightingCharacterOwner->GetActorRotation() + GrabAsset->RotationOffset;
		OnRep_IsGrabbed(false);
	}
}
#pragma endregion Grabbing
#pragma region Projectiles
void UCharacterActionManager::Server_SpawnProjectile_Implementation(TSubclassOf<AProjectile> Projectile, const FVector& Location, const FRotator& Rotation)
{
	if (!IsValid(Projectile) || !IsValid(GetWorld()))
		return;
	
	FActorSpawnParameters SpawnParameters;
	SpawnParameters.Owner = FightingCharacterOwner;
	SpawnParameters.Instigator = FightingCharacterOwner;
	AProjectile* ProjectileObject = Cast<AProjectile>(GetWorld()->SpawnActor<AProjectile>(Projectile, Location, Rotation, SpawnParameters));
	ProjectileObject->FightingCharacterOwner = FightingCharacterOwner;
}
#pragma endregion Projectiles








