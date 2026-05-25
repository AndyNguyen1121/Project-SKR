// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "StartMenu.generated.h"

/**
 * 
 */
UCLASS(Blueprintable)
class PROJECTSKR_API UStartMenu : public UUserWidget
{
	GENERATED_BODY()
	
protected:
	void NativeConstruct() override;

	UFUNCTION()
	void CompleteSelect(FPlatformUserId id, APlayerController* con);

protected:
	UPROPERTY(meta = (BindWidget))
	class UTextBlock* StartTextBlock;

	UPROPERTY(EditDefaultsOnly)
	TSubclassOf <class AStartMainPawn> PawnClass;

	
	TArray<class APlayerController*> LocalControllers;

	UPROPERTY(EditDefaultsOnly)
	TSubclassOf<class UMainMenu> MainMenuWidget;

	class UMainMenu* Menu;
	
	
};
