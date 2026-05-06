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

	// Called every frame
	virtual void Tick(float DeltaTime) override;

	UFUNCTION(Server, Reliable)
	void Server_ChangeDebugColor(const FColor& Color);
	
	int HitBoxIndex;
	
	virtual void InitializeBox(const FBoxInfo& BoxInfo, AFightingCharacter* FightingCharacter, int IndexInSet, int IndexInInfo, UFightingCharacterDataAsset* DataAsset) override;

	void EnableHitBoxDamage();
	
	void DisableHitBoxDamage();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	void DrawDebugBoxes(FColor Color) override;
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	UPROPERTY(VisibleAnywhere)
	bool bHitBoxCanDamage;
	
	UPROPERTY(VisibleAnywhere, Replicated)
	float Damage;
	
	UPROPERTY(VisibleAnywhere, Replicated)
	EHitBoxType HitBoxType;

	FVector AttackVelocity;

	FVector PreviousPosition;

	UFUNCTION()
	void OnBoxOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

	UFUNCTION(Server, Reliable)
	void Server_DealDamage(AActor* OtherActor, UFightingCharacterDataAsset* DataAsset, FAttackAttributes AttackAttributes, FVector HitBoxVelocity);
	
};
