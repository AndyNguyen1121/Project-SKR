// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "StunDurationBar.generated.h"

class AFightingCharacter;
/**
 * 
 */
UCLASS()
class PROJECTSKR_API UStunDurationBar : public UUserWidget
{
	GENERATED_BODY()

protected:
	void NativeConstruct() override;

	void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;

private:
	UPROPERTY(meta = (BindWidget))
	class UProgressBar* StunDurationBar;

	UPROPERTY()
	AFightingCharacter* FightingCharacter;

	UFUNCTION()
	void UpdateStunDurationBar(float Duration, float MaxDuration);

public:
	UFUNCTION(BlueprintCallable)
	void RegisterPlayer(class AFightingCharacter* player);
};
