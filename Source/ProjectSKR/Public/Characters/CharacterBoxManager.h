// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "DataAssets/FightingCharacterDataAsset.h"
#include "CharacterBoxManager.generated.h"


class ABlockBox;
class AHurtBox;
class AHitBox;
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

	UFUNCTION(Server, Reliable)
	void Server_InitializeBoxes(UFightingCharacterDataAsset* BoxDataAsset);
	
	UFUNCTION(Server, Reliable)
	void Server_CreateBoxPools();

	UFUNCTION(Server, Reliable)
	void Server_DestroyAllBoxes();

	UPROPERTY()
	UFightingCharacterDataAsset* CurrentDataAsset;

private:
	UPROPERTY(EditAnywhere, meta=(AllowPrivateAccess))
	TSubclassOf<AHitBox> HitBoxBP;

	UPROPERTY(EditAnywhere, meta=(AllowPrivateAccess))
	TSubclassOf<AHurtBox> HurtBoxBP;

	UPROPERTY(EditAnywhere, meta=(AllowPrivateAccess))
	TSubclassOf<ABlockBox> BlockBoxBP;
	
	/*void SpawnHurtBoxes(const FBoxInfo& HurtBoxSet, UFightingCharacterDataAsset* DataAsset, int index);
	void SpawnHitBoxes(const FHitBoxSet& HitBoxSet, UFightingCharacterDataAsset* DataAsset);
	void SpawnBlockBoxes(const FBlockBoxSet& BlockBoxSet, UFightingCharacterDataAsset* DataAsset);*/

	void SpawnBox(const FBoxInfo& BoxInfo, UFightingCharacterDataAsset* DataAsset, int IndexInInfo, int IndexInPool);

	UFUNCTION(Server, Reliable)
	void Server_ChangeCurrentDataAsset(UFightingCharacterDataAsset* DataAsset);
	
	UPROPERTY()
	TArray<AHitBox*> ActiveHitBoxes;

	UPROPERTY()
	TArray<AHurtBox*> ActiveHurtBoxes;

	UPROPERTY()
	TArray<ABlockBox*> ActiveBlockBoxes;

	UPROPERTY(VisibleAnywhere)
	TArray<AHitBox*> HitBoxPool;

	UPROPERTY(VisibleAnywhere)
	TArray<AHurtBox*> HurtBoxPool;

	UPROPERTY(VisibleAnywhere)
	TArray<ABlockBox*> BlockBoxPool;

	
 
	
};
