// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Game/GameState/FightingGameState.h"
#include "MainMenu.generated.h"

/**
 * 
 */

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnPlayModeSelected, EGameType, SelectedType);
UCLASS(Blueprintable)
class PROJECTSKR_API UMainMenu : public UUserWidget
{
	GENERATED_BODY()
	
protected:
	void NativeConstruct() override;

	
public:
	UFUNCTION()
	void SelectOnline();

	UFUNCTION()
	void SelectLocal();

	UFUNCTION()
	void SelectTraining();

	//UFUNCTION(BlueprintCallable)
	void MoveSelect(int MoveBy);

	void SelectItem();

	void SetPlayerCon(APlayerController* playerCon);
protected:
	UPROPERTY(BlueprintReadOnly)
	AFightingGameState* GameState;

	UPROPERTY(BlueprintAssignable)
	FOnPlayModeSelected OnPlayModeSelected;

	UPROPERTY(meta = (BindWidget))
	class UButton* OnlineButton;

	UPROPERTY(meta = (BindWidget))
	class UButton* LocalButton;

	UPROPERTY(meta = (BindWidget))
	class UButton* TrainingButton;

	TArray<class UButton*> Buttons;

	int PlayerPosition = 0;
	
	UPROPERTY(EditDefaultsOnly)
	FButtonStyle FocusedStyle;

	UPROPERTY(EditDefaultsOnly)
	FButtonStyle UnFocusedStyle;

	APlayerController* PlayerCon;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
	class USoundBase* ClickButtonSound;

	class UFightingGameInstance* instance;

};
