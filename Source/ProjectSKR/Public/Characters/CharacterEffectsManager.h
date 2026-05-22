// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "CharacterEffectsManager.generated.h"


class AFightingCharacter;
class UNiagaraSystem;

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class PROJECTSKR_API UCharacterEffectsManager : public UActorComponent
{
	GENERATED_BODY()

public:
	// Sets default values for this component's properties
	UCharacterEffectsManager();

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

	UPROPERTY()
	AFightingCharacter* FightingCharacterOwner;

public:
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType,
	                           FActorComponentTickFunction* ThisTickFunction) override;

	UFUNCTION(Server, Reliable)
	void Server_PlayHitEffect(FVector Location, FRotator Rotation);

	UFUNCTION(NetMulticast, Reliable)
	void Multicast_PlayHitEffect(FVector Location, FRotator Rotation);

	UPROPERTY(EditAnywhere)
	UNiagaraSystem* HitEffect;
};
