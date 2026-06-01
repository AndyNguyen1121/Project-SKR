// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "CharacterActionManager.generated.h"


class UGrabReactDataAsset;
class AFightingCharacter;
class AProjectile;

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnGrabRelease);
UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class PROJECTSKR_API UCharacterActionManager : public UActorComponent
{
	GENERATED_BODY()
protected:
	UCharacterActionManager();
	virtual void BeginPlay() override;
	virtual void TickComponent(float DeltaTime, ELevelTick TickType,
							   FActorComponentTickFunction* ThisTickFunction) override;
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

protected:
	AFightingCharacter* FightingCharacterOwner;
	
public:
	UFUNCTION(Server, Reliable)
	void Server_AttemptToGrab(AFightingCharacter* Enemy);
	
	UFUNCTION(Server, Reliable)
	void Server_GetGrabbed(AFightingCharacter* Grabber);

	UFUNCTION(Server, Reliable)
	void Server_InitiateGrab();

	UFUNCTION(Server, Reliable)
	void Server_ReleaseFromGrab();

	void ActivateThrowBreak();

	UFUNCTION()
	void OnRep_IsGrabbed(bool Grabbed);

	UFUNCTION(Server, Reliable)
	void Server_TryActivateThrowBreak();
	
	UFUNCTION(Server, Reliable)
	void Server_SpawnProjectile(TSubclassOf<AProjectile> Projectile, const FVector& Location, const FRotator& Rotation);

public:
	UPROPERTY(Replicated, EditAnywhere)
	UGrabReactDataAsset* ZuraGrabReaction;

	UPROPERTY(Replicated, EditAnywhere)
	UGrabReactDataAsset* CJGrabReaction;

	UPROPERTY()
	UGrabReactDataAsset* CurrentGrabReaction;

	UPROPERTY(Replicated)
	FRotator NewRotation;

	UPROPERTY(ReplicatedUsing=OnRep_IsGrabbed)
	bool bIsGrabbed;

	// Victim
	UPROPERTY(Replicated)
	AFightingCharacter* GrabbedByCharacter;

	UPROPERTY(Replicated)
	int32 FramesSinceGrabbed;
	
};
