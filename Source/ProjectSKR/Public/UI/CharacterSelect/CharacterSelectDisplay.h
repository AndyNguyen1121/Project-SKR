// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "CharacterSelectDisplay.generated.h"

/**
 * 
 */
UCLASS(Blueprintable)
class PROJECTSKR_API UCharacterSelectDisplay : public UUserWidget
{
	GENERATED_BODY()
	
protected:
	void NativeConstruct() override;

public:

	UFUNCTION()
	void LoadData(FString CharacterName, UTexture2D* Portrait);


	UFUNCTION()
	void SetLockedInStatus(bool isLockedIn);

	UFUNCTION()
	bool GetIsLockedIn();
protected:
	UPROPERTY(BlueprintReadWrite, meta = (BindWidget))
	class UTextBlock* CharacterNameDisplay;

	UPROPERTY(BlueprintReadWrite, meta = (BindWidget))
	class UImage* CharacterPortrait;
	//UPROPERTY(BlueprintReadWrite, meta = (BindWidget))
	//class UImage* CharacterBG;

	UPROPERTY(BlueprintReadWrite, meta = (BindWidget))
	class UTextBlock* LockedInView;

	bool IsLockedIn = false;
};
