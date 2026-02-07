// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "CharacterBoxManager.generated.h"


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
	AFightingCharacter* FightingCharacter;

public:
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType,
	                           FActorComponentTickFunction* ThisTickFunction) override;
private:
	UPROPERTY(EditAnywhere, meta=(AllowPrivateAccess))
	TSubclassOf<ABoxBase> HitBox;

	UFUNCTION(Server, Reliable)
	void Server_SpawnBox();
	void Server_SpawnBox_Implementation();

	bool bSpawned;
};
