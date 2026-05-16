// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BoxBase.h"
#include "HurtBox.generated.h"

class AFightingCharacter;

UCLASS()
class PROJECTSKR_API AHurtBox : public ABoxBase
{
	GENERATED_BODY()

public:
	AHurtBox();
	
	virtual void InitializeBox(const FBoxInfo& BoxInfo, AFightingCharacter* FightingCharacter, int IndexInSet, int IndexInInfo, UFightingCharacterDataAsset* DataAsset) override;
	
	virtual void Tick(float DeltaTime) override;

	void SoftDisable();

	void SoftEnable();

	UPROPERTY(ReplicatedUsing = OnRep_HurtBoxEnabled, VisibleAnywhere)
	bool bHurtBoxEnabled;

	UFUNCTION()
	void OnRep_HurtBoxEnabled(bool Active);

	UFUNCTION(Server, Reliable)
	void Server_SetHurtBoxEnabled(bool Enabled);

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	virtual void GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const override;
	
	void DrawDebugBoxes(FColor Color) override;
	
};
