// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "ComboDisplay.generated.h"

/**
 * 
 */
UCLASS()
class PROJECTSKR_API UComboDisplay : public UUserWidget
{
	GENERATED_BODY()

protected:

	void NativeConstruct() override;

	void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;

public:
	UFUNCTION(BlueprintCallable)
	void RegisterPlayer(class AFightingCharacter* player);


	UFUNCTION(BlueprintCallable)
	void UpdateComboCount();

	UFUNCTION(BlueprintCallable)
	void UpdateComboMeter(float MeterPercent);
protected:
	UPROPERTY(meta = (BindWidget))
	class UTextBlock* ComboCountDisplay;

	UPROPERTY(meta = (BindWidget))
	class UProgressBar* ComboSpinOutMeter;

	UPROPERTY(BlueprintReadWrite)
	class AFightingCharacter* Player;

	UPROPERTY(EditDefaultsOnly)
	float DecayTime = 2;

	float CurrentTime = 0;
	bool IsDecaying = false;
	int ComboCount = 0;
	
};
