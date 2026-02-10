// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "BoxBase.generated.h"

class UBoxComponent;

UCLASS()
class PROJECTSKR_API ABoxBase : public AActor
{
	GENERATED_BODY()

protected:
	virtual void BeginPlay() override;
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
	

public:
	ABoxBase();
	virtual void Tick(float DeltaTime) override;

	UFUNCTION(NetMulticast, Reliable)
	void Multicast_DrawDebug(const FColor& Color);

	UFUNCTION(Server, Reliable)
	void Server_DrawDebug(const FColor& Color);

	UFUNCTION(Server, Reliable)
	void SetBoxSize(FVector Size);

	FName BoneName;

	UPROPERTY(EditAnywhere, Instanced)
	UBoxComponent* BoxCollider;

	UPROPERTY(ReplicatedUsing= OnRep_BoxExtents)
	FVector BoxExtents;

	UFUNCTION()
	void OnRep_BoxExtents();
};
