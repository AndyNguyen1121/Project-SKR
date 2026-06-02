// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "ControllerSelectWidget.generated.h"

/**
 * 
 */
UCLASS()
class PROJECTSKR_API UControllerSelectWidget : public UUserWidget
{
	GENERATED_BODY()
	
protected:
	void NativeConstruct() override;

	//bool MatchesAnyPlatforms();

public:
	UFUNCTION()
	void MoveController(int MoveChange, class UControllerIcon* IconToMove);

	UFUNCTION()
	void ConfirmCharacters();

	UFUNCTION()
	FPlatformUserId CreatePlayerID(int index);

private:
	FPlatformUserId GetPlatformFromBox(class UVerticalBox* VertBox);

protected:
	UPROPERTY(BlueprintReadOnly, meta = (BindWidget))
	class UVerticalBox* DefaultControllerBox;

	UPROPERTY(BlueprintReadOnly, meta = (BindWidget))
	class UVerticalBox* Player1Box;

	UPROPERTY(BlueprintReadOnly, meta = (BindWidget))
	class UVerticalBox* Player2Box;

	UPROPERTY(EditDefaultsOnly, Category = "Subclass Setting")
	TSubclassOf<class UControllerIcon> ControllerWidget;

	UPROPERTY(EditDefaultsOnly, Category = "Subclass Setting")
	TSubclassOf<class AControllerSelectPawn> ControllerPawn;

	UPROPERTY()
	TArray<class UControllerIcon*> Controllers;

	TArray<FPlatformUserId> PlatformIDs;
	class UFightingGameInstance* instance;
};
