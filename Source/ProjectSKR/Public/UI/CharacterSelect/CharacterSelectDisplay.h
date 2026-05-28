// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "UI/CharacterSelect/CharacterSelectUI.h"
#include "CharacterSelectDisplay.generated.h"

//class CharacterSelectUI* FOnSelectStateChange;
//delegate 
/**
 * 
 */
//DECLARE_MULTICAST_DELEGATE_OneParam(FOnSelectStateChange, ECharacterSelectState, NewSate)
//TMulticastDelegate<FOnSelectStateChange> FOnSelectStateChange;

//typedef TMulticastDelegate<FOnSelectStateChange> FOnSelectStateChange;

UCLASS(Blueprintable)
class PROJECTSKR_API UCharacterSelectDisplay : public UUserWidget
{
	GENERATED_BODY()
	
protected:
	void NativeConstruct() override;

	UFUNCTION()
	void OnSelectStateUpdate(ECharacterSelectState NewState);
public:

	UFUNCTION()
	void LoadData(FString CharacterName, UTexture2D* Portrait);


	UFUNCTION()
	void SetLockedInStatus(bool isLockedIn);

	UFUNCTION()
	bool GetIsLockedIn();

	//TMulticastDelegate<FOnSelectStateChange&>
	void ChangeChromaDisplay(ESlateVisibility NewVisibility);

	void SetDelegateRef(FOnSelectStateChange& Callback);

	UCharacterChromaSelect* GetChromaSelectDisplay();

	UPROPERTY(EditDefaultsOnly, meta = (BindWidget))
	class UCharacterChromaSelect* ChromaSelectDisplay;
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
