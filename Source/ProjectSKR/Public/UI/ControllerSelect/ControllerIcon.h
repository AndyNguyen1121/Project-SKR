// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "ControllerIcon.generated.h"

/**
 * 
 */
UCLASS()
class PROJECTSKR_API UControllerIcon : public UUserWidget
{
	GENERATED_BODY()
	
protected:
	void NativeConstruct() override;

public:
	UFUNCTION(BlueprintCallable)
	void SetPlayerControllerIndex(int index);

	int GetControllerIndex() { return PlayerControllerIndex; }

protected:
	UPROPERTY(BlueprintReadOnly, meta = (BindWidget))
	class UImage* ControllerIcon;

	UPROPERTY(BlueprintReadOnly, meta = (BindWidget))
	class UTextBlock* PlayerNumber;

	UPROPERTY(BlueprintReadWrite, meta = (ExposeOnSpawn = "true"))
	int PlayerControllerIndex;

public:
	UPROPERTY(BlueprintReadOnly)
	int IconControllerID;
	UPROPERTY(BlueprintReadOnly)
	FPlatformUserId Platform;


	int CurrentPosition = 1;
};
