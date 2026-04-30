// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "BattleUI.generated.h"

class AFightingCharacter;
class UProgressBar;
/**
 * 
 */
UCLASS(Blueprintable)
class PROJECTSKR_API UBattleUI : public UUserWidget
{
	GENERATED_BODY()

protected:
	virtual void NativeConstruct() override;

protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta= (BindWidget))
	UProgressBar* Player1HealthBar;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta= (BindWidget))
	UProgressBar* Player2HealthBar;

	UFUNCTION()
	float GetPlayer1HealthBarPercentage();

	UFUNCTION()
	float GetPlayer2HealthBarPercentage();

	

public:
	UPROPERTY(BlueprintReadWrite)
	AFightingCharacter* Player1;

	UPROPERTY(BlueprintReadWrite)
	AFightingCharacter* Player2;

	UPROPERTY(BlueprintReadWrite, meta = (BindWidget))
	class UComboDisplay* Player1ComboDisplay;

	UPROPERTY(BlueprintReadWrite, meta = (BindWidget))
	class UComboDisplay* Player2ComboDisplay;
};
