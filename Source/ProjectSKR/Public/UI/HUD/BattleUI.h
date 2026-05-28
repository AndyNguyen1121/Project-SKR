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

	void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;

public:

	/*UFUNCTION(BlueprintCallable, Client, Reliable)
	void UpdateTime(float time, float MaxTime);
	void UpdateTime_Implementation(float time, float MaxTime);*/

protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta= (BindWidget))
	class UHealthBar* Player1HealthBar;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta= (BindWidget))
	class UHealthBar* Player2HealthBar;


	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta= (BindWidget))
	class UStunDurationBar* Player1StunDurationBar;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta= (BindWidget))
	class UStunDurationBar* Player2StunDurationBar;

	/*UFUNCTION()
	float GetPlayer1HealthBarPercentage();

	UFUNCTION()
	float GetPlayer2HealthBarPercentage();*/

public:
	//void StartTakeDamage(AFightingCharacter* Character);

	UFUNCTION(BlueprintCallable)
	void AssignPlayer1HealthBar(AFightingCharacter* Character);
	UFUNCTION(BlueprintCallable)
	void AssignPlayer2HealthBar(AFightingCharacter* Character);

	UFUNCTION(BlueprintCallable)
	void RegisterPlayer1(AFightingCharacter* Character);

	UFUNCTION(BlueprintCallable)
	void RegisterPlayer2(AFightingCharacter* Character);

	UFUNCTION()
	bool IsCharacterRegister(int index);

	void SetMaxTime(float MaxTime);

	UFUNCTION()
	float UpdateHourglass();

public:
	UPROPERTY(BlueprintReadWrite)
	AFightingCharacter* Player1;

	UPROPERTY(BlueprintReadWrite)
	AFightingCharacter* Player2;

	UPROPERTY(BlueprintReadWrite, meta = (BindWidget))
	class UComboDisplay* Player1ComboDisplay;

	UPROPERTY(BlueprintReadWrite, meta = (BindWidget))
	class UComboDisplay* Player2ComboDisplay;

protected:
	UPROPERTY(BlueprintReadWrite, meta = (BindWidget))
	class UTextBlock* RoundTimerDisplay;

	UPROPERTY(BlueprintReadOnly)
	bool IsTimerRunning = false;


	FNumberFormattingOptions Options;

	UPROPERTY(BlueprintReadOnly)
	class AFightingGameState* GameState;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (BindWidget))
	class UProgressBar* HourglassDisplay;

};
