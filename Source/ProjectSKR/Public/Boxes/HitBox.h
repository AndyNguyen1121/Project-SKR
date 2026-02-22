// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Boxes/BoxBase.h"
#include "HitBox.generated.h"

UCLASS()
class PROJECTSKR_API AHitBox : public ABoxBase
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	AHitBox();
	int HitBoxIndex;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	void DrawDebugBoxes(FColor Color) override;

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;
};
