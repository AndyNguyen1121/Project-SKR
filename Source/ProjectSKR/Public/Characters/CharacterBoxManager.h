// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "CharacterBoxManager.generated.h"


class UCombatDefaultDataAsset;
struct FBlockBoxInfo;
struct FHurtBoxInfo;
struct FHitBoxInfo;
class UFightingCharacterDataAsset;
struct FBlockBoxSet;
struct FHitBoxSet;
struct FHurtBoxSet;
struct FBoxSet;
class ABoxBase;
class AFightingCharacter;

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class PROJECTSKR_API UCharacterBoxManager : public UActorComponent
{
	GENERATED_BODY()

public:
	// Sets default values for this component's properties
	UCharacterBoxManager();

protected:
	// Called when the game starts
	virtual void BeginPlay() override;
	AFightingCharacter* FightingCharacter;

public:
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType,
	                           FActorComponentTickFunction* ThisTickFunction) override;
	
	void InitializeBoxes(UFightingCharacterDataAsset* BoxDataAsset);

private:
	UPROPERTY(EditAnywhere, meta=(AllowPrivateAccess))
	TSubclassOf<ABoxBase> HitBoxBP;

	UPROPERTY(EditAnywhere, meta=(AllowPrivateAccess))
	TSubclassOf<ABoxBase> HurtBoxBP;

	UPROPERTY(EditAnywhere, meta=(AllowPrivateAccess))
	TSubclassOf<ABoxBase> BlockBoxBP;
	
	void SpawnHurtBoxes(const FHurtBoxSet& HurtBoxSet);
	void SpawnHitBoxes(const FHitBoxSet& HitBoxSet);
	void SpawnBlockBoxes(const FBlockBoxSet& BlockBoxSet);

	UFUNCTION(Server, Reliable)
	void Server_DestroyAllBoxes();

	UFUNCTION(Server, Reliable)
	void Server_SpawnHitBox(const FHitBoxInfo& HitBoxInfo, int BoxIndex);

	UFUNCTION(Server, Reliable)
	void Server_SpawnHurtBox(const FHurtBoxInfo& HurtBoxInfo, int BoxIndex);

	UFUNCTION(Server, Reliable)
	void Server_SpawnBlockBox(const FBlockBoxInfo& BlockBoxInfo, int BoxIndex);

	UFUNCTION(Server, Reliable)
	void Server_ChangeCurrentDataAsset(UFightingCharacterDataAsset* DataAsset);

	UPROPERTY()
	UFightingCharacterDataAsset* CurrentDataAsset;
	
	UPROPERTY()
	TArray<TWeakObjectPtr<AActor>> HitBoxes;

	UPROPERTY()
	TArray<TWeakObjectPtr<AActor>> HurtBoxes;

	UPROPERTY()
	TArray<TWeakObjectPtr<AActor>> BlockBoxes;
 
	
};
