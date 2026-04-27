// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Components/Image.h"
#include "CharacterSelectUI.generated.h"

/**
 * 
 */
UCLASS(Blueprintable)
class PROJECTSKR_API UCharacterSelectUI : public UUserWidget
{
	GENERATED_BODY()

protected:
	void NativeConstruct() override;
	

	UFUNCTION(BlueprintCallable)
	void MoveHover(class UPlayerCharacterHover* hover, FVector2D MoveBy);

	UFUNCTION(BlueprintCallable)
	void MoveHoverInt(int PlayerIndex, FVector2D MoveBy);

	UFUNCTION(BlueprintCallable)
	bool SelectCharacter(class UPlayerCharacterHover* hover, class UCharacterSelectButton*& SelectedCharater);

	UFUNCTION(BlueprintCallable)
	bool DeselectCharacter(class UPlayerCharacterHover* hover);

	UFUNCTION(BlueprintPure)
	UPlayerCharacterHover* GetHoverAtIndex(int Index) { return Index > Players.Num()-1 ? nullptr : Players[Index]; }

	void CheckAllOverlap(int StartIndex = 0);

	//UFUNCTION()
	//UFUNCTION(BlueprintCallable)
	//void MovePlayer1Hover(FVector2D MoveBy);

	//UFUNCTION(BlueprintCallable)
	//void MovePlayer2Hover(FVector2D MoveBy);

	//UFUNCTION(BlueprintCallable)
	//void MoveSlot(class UGridSlot* ToMove, FVector2D Pos);

protected:
	//UPROPERTY(BlueprintReadWrite, VisibleAnywhere, meta = (BindWidget))
	//UImage* P1Hover;

	/*UPROPERTY(BlueprintReadWrite, VisibleAnywhere, meta = ())
	class UPlayerCharacterHover* Player1Hover;

	UPROPERTY(BlueprintReadWrite, VisibleAnywhere, meta = (BindWidget))
	class UPlayerCharacterHover* Player2Hover;*/

	UPROPERTY(BlueprintReadWrite, meta = (BindWidget))
	class UGridPanel* CharacterGrid;

	UPROPERTY(BlueprintReadWrite, meta = (BindWidget))
	class UCharacterSelectDisplay* Character1Display;

	//UPROPERTY(BlueprintReadWrite, EditDefaultsOnly)
	//FVector2D P1Pos = {0,1};

	UPROPERTY(BlueprintReadWrite)
	TMap<FVector2D, class UCharacterSelectButton*> CharacterButtonList;

	UPROPERTY(BlueprintReadWrite)
	FVector2D MinGridPos = {1000000, 1000000};

	UPROPERTY(BlueprintReadWrite)
	FVector2D MaxGridPos = {0,0};

	
	UPROPERTY(EditDefaultsOnly)
	int NumberOfPlayers = 1;

	UPROPERTY(BlueprintReadOnly)
	TArray<class UPlayerCharacterHover*> Players;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Hover Formatting")
	UTexture2D* DefaultTexture;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Hover Formatting")
	UTexture2D* BottomHalfTexture;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Hover Formatting")
	UTexture2D* TopHalfTexture;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Hover Formatting")
	TArray<FColor> PlayerHoverColors;
	//class UGridSlot* P1Slot;
};
