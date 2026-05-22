// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "RematchWidget.generated.h"

/**
 * 
 */
UCLASS()
class PROJECTSKR_API URematchWidget : public UUserWidget
{
	GENERATED_BODY()
	
protected:
	void NativeConstruct() override;

	UFUNCTION()
	void Rematch();

	UFUNCTION()
	void CharacterSelect();

	UFUNCTION()
	void MainMenu();

public:
	UFUNCTION(BlueprintCallable)
	void MovePlayerInput(int MoveBy, APlayerController* PlayerToMove);

	UFUNCTION(BlueprintCallable)
	void SelectButton();

	void SetControllerFocus(APlayerController* con);

protected:
	UPROPERTY(meta = (BindWidget))
	class UButton* RematchButton;

	UPROPERTY(meta = (BindWidget))
	class UButton* CharacterSelectButton;

	UPROPERTY(meta = (BindWidget))
	class UButton* ReturnToMenuButton;

	UPROPERTY(EditDefaultsOnly)
	TSoftObjectPtr<UWorld> RematchWorld;

	UPROPERTY(EditDefaultsOnly)
	TSoftObjectPtr<UWorld> CharacterSelectWorld;

	UPROPERTY(EditDefaultsOnly)
	TSoftObjectPtr<UWorld> MainMenuWorld;

	UPROPERTY(EditDefaultsOnly, Category = "ButtonStyle")
	FButtonStyle Focused;

	UPROPERTY(EditDefaultsOnly, Category = "ButtonStyle")
	FButtonStyle NotFocused;

	TArray<class UButton*> Buttons;

	int CurrentPos = 0;
};
