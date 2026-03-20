// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "DataAssets/FightingCharacterDataAsset.h"
#include "BoxBase.generated.h"

class AFightingCharacter;
struct FBoxInfo;
class UBoxComponent;

UCLASS()
class PROJECTSKR_API ABoxBase : public AActor
{
	GENERATED_BODY()

protected:
	virtual void BeginPlay() override;
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	UPROPERTY(Replicated)
	FColor DebugColor;
	virtual void DrawDebugBoxes(FColor Color);

public:
	ABoxBase();
	virtual void Tick(float DeltaTime) override;

	UFUNCTION(Server, Reliable)
	void SetBoxSize(FVector Size);

	UPROPERTY(EditAnywhere, Instanced)
	UBoxComponent* BoxCollider;

	UPROPERTY(ReplicatedUsing= OnRep_BoxExtents)
	FVector BoxExtents;

	UPROPERTY()
	UFightingCharacterDataAsset* CurrentDataAsset;

	FVector LastBoneOffset;

	FBoxInfo CurrentBoxInfo;

	int BoxSetIndex;
	int InfoIndex;

	UFUNCTION(BlueprintCallable)
	virtual void InitializeBox(const FBoxInfo& BoxInfo, AFightingCharacter* FightingCharacter, int IndexInSet, int IndexInInfo, UFightingCharacterDataAsset* DataAsset);

	UFUNCTION()
	void OnRep_BoxExtents();

	UFUNCTION()
	void DisableActor();

	UPROPERTY()
	AFightingCharacter* FightingCharacterOwner;
};
