// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Components/Image.h"
#include "Game/GameState/FightingGameState.h"
#include "CharacterSelectUI.generated.h"

UCLASS(Blueprintable)
class PROJECTSKR_API UCharacterSelectUI : public UUserWidget
{
	GENERATED_BODY()

protected:
	void NativeConstruct() override;
	

	//UFUNCTION(BlueprintCallable)
	//void MoveHover(class UPlayerCharacterHover* hover, FVector2D MoveBy);

	

	//UFUNCTION(BlueprintCallable)
	//bool SelectCharacter(class UPlayerCharacterHover* hover, class UCharacterSelectButton*& SelectedCharater);


	UFUNCTION(BlueprintPure)
	UPlayerCharacterHover* GetHoverAtIndex(int Index) { return Index > Players.Num()-1 ? nullptr : Players[Index]; }

	void CheckAllOverlap(int StartIndex = 0);

	void LoadPlayerDisplayData(int PlayerIndex);

	void LockInCharacter(int PlayerIndex, bool IsLockedIn);

	bool RandomSelect(class URandomSelectButton* RandButton, FVector2D location, int PlayerIndex, class UCharacterSelectButton*& SelectedCharater);

	UFUNCTION()
	void DoneWithPlayer(bool IsDone, class ACharacterSelectPawn* Pawn);

	void SetCharacterClass(int PlayerIndex);
public:

	UFUNCTION(BlueprintCallable)
	bool SelectCharacterInt(int PlayerIndex, class UCharacterSelectButton*& SelectedCharater);

	UFUNCTION(BlueprintCallable)
	bool DeselectCharacterInt(int PlayerIndex);

	UFUNCTION(BlueprintCallable, BlueprintPure, BlueprintGetter)
	bool GetAreBothLockedIn() { return BothCharacterLockedIn; }

	UFUNCTION(BlueprintImplementableEvent)
	void FinishCharacterSelect();

	UFUNCTION(BlueprintCallable)
	void MoveHoverInt(int PlayerIndex, FVector2D MoveBy);

	UFUNCTION(BlueprintPure)
	bool GetPlayerLockinStatus(int PlayerIndex);

	bool GetIsConfirmVisiable();

	UFUNCTION(BlueprintCallable)
	void RemoveConfirmWidget(int PlayerIndex);

	

protected:

	UPROPERTY(BlueprintReadWrite, meta = (BindWidget))
	class UGridPanel* CharacterGrid;

	UPROPERTY(BlueprintReadWrite, meta = (BindWidget))
	class UCharacterSelectDisplay* Character1Display;


	UPROPERTY(BlueprintReadWrite, meta = (BindWidget))
	class UCharacterSelectDisplay* Character2Display;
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

	UPROPERTY(BlueprintReadWrite, EditDefaultsOnly)
	EGameType SelectType;

	UPROPERTY(BlueprintReadOnly)
	class UFightingGameInstance* GameInstance;

	UPROPERTY(BlueprintGetter = GetAreBothLockedIn)
	bool BothCharacterLockedIn = false;

	UPROPERTY(EditDefaultsOnly)
	TSubclassOf<class UCharacterSelectConfirm> ConfirmWidgetClass;

	UPROPERTY(BlueprintReadOnly)
	class UCharacterSelectConfirm* ConfirmWidget;

	UPROPERTY(EditDefaultsOnly)
	TSubclassOf<class ACharacterSelectPawn> PlayerToSpawn;
 
	bool Player1Locked = false;
	bool Player2Locked = false;
};
