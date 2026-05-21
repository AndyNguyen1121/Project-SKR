// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "PauseMenu.generated.h"

/**
 * 
 */
UCLASS()
class PROJECTSKR_API UPauseMenu : public UUserWidget
{
	GENERATED_BODY()
	
protected:
	void NativeConstruct() override;


	UFUNCTION()
	void OnUpdateGameState(EGameState NewGameState);

	UFUNCTION()
	void ResumeGame();

protected:
	UPROPERTY(BlueprintReadWrite, EditDefaultsOnly, meta = (BindWidget))
	class UButton* Resume;

	//UPROPERTY(BlueprintCallable, meta = (BindWidget))
	//class UButton* Settings;

	UPROPERTY(BlueprintReadWrite, EditDefaultsOnly, meta = (BindWidget))
	class UButton* ToMainMenu;

	UPROPERTY(BlueprintReadWrite, EditDefaultsOnly, meta = (BindWidget))
	class UButton* Quit;

	class AFightingGameState* FightingGameState;

private:
	EGameState LastGameState;
};
