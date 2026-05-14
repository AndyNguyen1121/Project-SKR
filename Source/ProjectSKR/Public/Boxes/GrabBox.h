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
	virtual void GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const override;

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	UFUNCTION()
	void OnBoxOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

	UFUNCTION(Server, Reliable)
	void Server_ChangeDebugColor(const FColor& Color);

	UFUNCTION(Server, Reliable)
	void Server_SetGrabBoxEnabled(bool Active);

	UFUNCTION()
	void OnRep_GrabBoxEnabled(bool Active);

private:
	UPROPERTY(ReplicatedUsing=OnRep_GrabBoxEnabled)
	bool bGrabBoxEnabled;
};
