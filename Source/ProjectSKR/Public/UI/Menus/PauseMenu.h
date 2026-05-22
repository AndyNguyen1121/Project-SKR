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

	UFUNCTION()
	void OnPlayerPause();

public:
	void MovePlayerBy(int MoveBy);

	void SelectItem();

protected:
	UPROPERTY(BlueprintReadWrite, EditDefaultsOnly, meta = (BindWidget))
	class UButton* Resume;

	UPROPERTY(BlueprintReadWrite, EditDefaultsOnly, meta = (BindWidget))
	class UButton* ToMainMenu;

	UPROPERTY(BlueprintReadWrite, EditDefaultsOnly, meta = (BindWidget))
	class UButton* Quit;

	class AFightingGameState* FightingGameState;

	UPROPERTY(EditDefaultsOnly)
	TSubclassOf<class APauseWidgetNav> NavWidgetClass;

	class APauseWidgetNav* NavWidget;

	int PlayerPosition = 0;

	UPROPERTY(EditDefaultsOnly, Category = "Button Syle")
	FButtonStyle NotFocused;
	UPROPERTY(EditDefaultsOnly, Category = "Button Syle")
	FButtonStyle Focused;

	TArray<class UButton*> Buttons;

private:
	EGameState LastGameState;

public:
	class APawn* OldPawn;
	class APlayerController* PlayerCon;
};
