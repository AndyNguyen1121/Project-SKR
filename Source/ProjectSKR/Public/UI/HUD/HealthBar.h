// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Widgets/Notifications/SProgressBar.h"
#include "HealthBar.generated.h"

class AFightingCharacter;
class UBattleUI;

USTRUCT()
struct FRedBarInfo
{
	GENERATED_BODY()
	
	float RedBarPercent = 1;

	float RedBarStartValue = -1;

	UPROPERTY(EditDefaultsOnly)
	float RedBarDecayTime = 0.5;
	
	bool AnimateRedBar = false;
	
	float ElapsedTime = 0;
};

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

	void HandleAnimateRedBar(FRedBarInfo& RedBarInfo, float InDeltaTime);

public:

	UFUNCTION(BlueprintCallable)
	void StartTakingDamage(AFightingCharacter* Character, float RemainingHealth, float DamageTaken);

	UFUNCTION(BlueprintCallable)
	void StoppedTakingDamage(AFightingCharacter* Character);

	UFUNCTION(BlueprintCallable)
	void LoadPlayerData(class AFightingCharacter* player);

	UFUNCTION()
	float UpdatePlayer1HealthBar();

	UFUNCTION()
	float UpdateRedBar();

public:
	UBattleUI* BattleUI;

protected:
	UPROPERTY(BlueprintReadWrite, meta = (BindWidget))
	class UProgressBar* RedBar;

	UPROPERTY(BlueprintReadWrite, meta = (BindWidget))
	class UProgressBar* HealthBar;

	UPROPERTY(EditAnywhere)
	TEnumAsByte<EProgressBarFillType::Type> BarOrientation;

	FRedBarInfo PlayerRedBarInfo;

	UPROPERTY(BlueprintReadWrite, meta = (ExposeOnSpawn = "true"))
	class AFightingCharacter* Player;
	
};
