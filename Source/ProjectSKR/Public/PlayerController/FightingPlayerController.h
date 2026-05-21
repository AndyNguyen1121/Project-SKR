// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "FightingPlayerController.generated.h"

/**
 * 
 */
UCLASS()
class PROJECTSKR_API AFightingPlayerController : public APlayerController
{
	GENERATED_BODY()
	AFightingPlayerController();

	UFUNCTION(Client, Reliable, BlueprintCallable)
	void Client_LeaveSession();

	FDelegateHandle DestroySessionDelegateHandle;

	void OnDestroySessionComplete(FName SessionName, bool bWasSuccessful);

//public:
	//void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
};
