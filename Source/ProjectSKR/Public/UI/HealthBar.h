// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Widgets/Notifications/SProgressBar.h"
#include "HealthBar.generated.h"

/**
 * 
 */
UCLASS()
class PROJECTSKR_API UHealthBar : public UUserWidget
{
	GENERATED_BODY()
	
protected:
	void NativeConstruct() override;

	void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;

	//void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

public:

	UFUNCTION(BlueprintCallable, Client, Reliable)
	void StartTakingDamage();
	void StartTakingDamage_Implementation();

	UFUNCTION(BlueprintCallable, Client, Reliable)
	void StoppedTakingDamage();
	void StoppedTakingDamage_Implementation();

	UFUNCTION(BlueprintCallable)
	void LoadPlayerData(class AFightingCharacter* player);

	UFUNCTION()
	float UpdateHealthBar();

	UFUNCTION()
	float UpdateRedBar();

protected:
	UPROPERTY(BlueprintReadWrite, meta = (BindWidget))
	class UProgressBar* RedBar;

	UPROPERTY(BlueprintReadWrite, meta = (BindWidget))
	class UProgressBar* HealthBar;

	UPROPERTY(EditAnywhere)
	TEnumAsByte<EProgressBarFillType::Type> BarOrientation;

	//UPROPERTY(Replicated)
	float RedBarPercent = 1;

	float RedBarStartValue = -1;

	UPROPERTY(EditDefaultsOnly)
	float RedBarDecayTime = 0.5;

	//UPROPERTY(Replicated)
	bool AnimateRedBar = false;

	//UPROPERTY(Replicated)
	float ElapsedTime = 0;

	UPROPERTY(BlueprintReadWrite, meta = (ExposeOnSpawn = "true"))
	class AFightingCharacter* Player;
	
};
