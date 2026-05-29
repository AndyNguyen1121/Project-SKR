// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "DataAssets/FightingCharacterDataAsset.h"
#include "GameFramework/Actor.h"
#include "Projectile.generated.h"

class AFightingCharacter;
class UBoxComponent;
struct FAttackAttributes;

UCLASS()
class PROJECTSKR_API AProjectile : public AActor
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	AProjectile();

	UPROPERTY(EditAnywhere)
	float Speed;

	UPROPERTY(EditAnywhere)
	FVector MoveDirection;
	
	UPROPERTY(EditAnywhere)
	FAttackAttributes AttackAttributes;

	UPROPERTY(VisibleAnywhere)
	AFightingCharacter* FightingCharacterOwner;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	void FixedUpdate();
	virtual void GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const override;

protected:
	bool bHitEnemy;

	FVector LocalMoveDirection;

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;

private:
	float FixedUpdateAccumulator;
	float FixedUpdateInterval = 1/60.f;

	UPROPERTY(VisibleAnywhere)
	UBoxComponent* HitCollider;

	UFUNCTION()
	void OnBoxOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

	UFUNCTION(Server, Reliable)
	void Server_DealDamage(AActor* OtherActor, FAttackAttributes AttackAttributeInfo, FVector HitBoxVelocity);

	
};
