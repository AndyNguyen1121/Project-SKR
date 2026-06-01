// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "DataAssets/FightingCharacterDataAsset.h"
#include "CharacterBoxManager.generated.h"


class AGrabBox;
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

	UPROPERTY()
	AFightingCharacter* FightingCharacterOwner;

public:
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType,
	                           FActorComponentTickFunction* ThisTickFunction) override;
	
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	UFUNCTION(Server, Reliable)
	void  Server_InitializeBoxes(UFightingCharacterDataAsset* BoxDataAsset, int SetIndex);
	
	UFUNCTION(Server, Reliable)
	void Server_CreateBoxPools();

	UFUNCTION()
	void DisableAllBoxes();
	
	UFUNCTION()
	void SetAllHitBoxDamageActive(bool SetActive);

	UFUNCTION()
	void SetAllGrabBoxesActive(bool SetActive);

	UFUNCTION(Server, Reliable)
	void Server_SetAllHurtBoxesActive(bool SetActive);

	UFUNCTION(Client, Reliable)
	void Client_SetAllHurtBoxesActive(bool SetActive);

	UFUNCTION()
	TArray<AActor*> RetrieveBoxActors(const EBoxType BoxType);

	UFUNCTION()
	void ChangeCurrentBoxSetIndex(int NewIndex);

public:

	UPROPERTY()
	UFightingCharacterDataAsset* CurrentDataAsset;
	
	UPROPERTY(Replicated, VisibleAnywhere)
	TArray<AHitBox*> AttachedHitBoxes;

	UPROPERTY(Replicated, VisibleAnywhere)
	TArray<AGrabBox*> AttachedGrabBoxes;

	UPROPERTY(Replicated, VisibleAnywhere)
	TArray<TWeakObjectPtr<AHurtBox>> AttachedHurtBoxes;
	
	int ActiveHitboxes;
	int ActiveGrabBoxes;

	UPROPERTY(Replicated, VisibleAnywhere)
	int ActiveHurtBoxes;

private:
	
	void SpawnBox(const FBoxInfo& BoxInfo, UFightingCharacterDataAsset* DataAsset, int IndexInInfo, int IndexInSet);

	UFUNCTION(Server, Reliable)
	void Server_ChangeCurrentDataAsset(UFightingCharacterDataAsset* DataAsset);

	UFUNCTION(NetMulticast, Reliable)
	void Multicast_DisableBoxCollision();

	UFUNCTION(NetMulticast, Reliable)
	void Multicast_InitializeBox(ABoxBase* Box, const FBoxInfo& BoxInfo, AFightingCharacter* Character, int IndexInSet, int IndexInInfo, UFightingCharacterDataAsset* DataAsset);

	UFUNCTION(NetMulticast, Reliable)
	void Multicast_DisableBox(ABoxBase* Box);

private:
	UPROPERTY(EditAnywhere, meta=(AllowPrivateAccess))
	TSubclassOf<AHitBox> HitBoxBP;

	UPROPERTY(EditAnywhere, meta=(AllowPrivateAccess))
	TSubclassOf<AHurtBox> HurtBoxBP;

	UPROPERTY(EditAnywhere, meta=(AllowPrivateAccess))
	TSubclassOf<ABlockBox> BlockBoxBP;

	UPROPERTY(EditAnywhere, meta=(AllowPrivateAccess))
	TSubclassOf<AGrabBox> GrabBoxBP;
	
	UPROPERTY(VisibleAnywhere)
	TArray<AHitBox*> HitBoxPool;

	UPROPERTY(VisibleAnywhere)
	TArray<AHurtBox*> HurtBoxPool;

	UPROPERTY(VisibleAnywhere)
	TArray<ABlockBox*> BlockBoxPool;

	UPROPERTY(VisibleAnywhere)
	TArray<AGrabBox*> GrabBoxPool;
};
