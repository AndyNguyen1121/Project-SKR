// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "CharacterActionManager.generated.h"


class AFightingCharacter;

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class PROJECTSKR_API UCharacterActionManager : public UActorComponent
{
	GENERATED_BODY()
protected:
	UCharacterActionManager();
	virtual void BeginPlay() override;
	virtual void TickComponent(float DeltaTime, ELevelTick TickType,
							   FActorComponentTickFunction* ThisTickFunction) override;
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

protected:
	AFightingCharacter* FightingCharacterOwner;
	
public:
	

public:
	void InitiateGrab(AFightingCharacter* Enemy);
	
	UFUNCTION(Server, Reliable)
	void Server_TryInitiateGrab(AFightingCharacter* Enemy);

	UPROPERTY(Replicated)
	bool bIsGrabbed;

	UPROPERTY(Replicated)
	AFightingCharacter* GrabbedByCharacter;
};
