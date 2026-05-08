// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BoxBase.h"
#include "GrabBox.generated.h"

UCLASS()
class PROJECTSKR_API AGrabBox : public ABoxBase
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	AGrabBox();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	UFUNCTION()
	void OnBoxOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

	void EnableGrabBox();
	
	void DisableGrabBox();

	UFUNCTION(Server, Reliable)
	void Server_ChangeDebugColor(const FColor& Color);

private:
	bool bGrabBoxEnabled;
};
