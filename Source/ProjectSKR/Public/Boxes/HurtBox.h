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
	// Sets default values for this actor's properties
	AHurtBox();
	int HurtBoxIndex;
	virtual void InitializeBox(const FBoxInfo& BoxInfo, AFightingCharacter* FightingCharacter, int IndexInSet, int IndexInInfo, UFightingCharacterDataAsset* DataAsset) override;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	void DrawDebugBoxes(FColor Color) override;

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;
};
