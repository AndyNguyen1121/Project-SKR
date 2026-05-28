// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Components/Image.h"
#include "Game/GameState/FightingGameState.h"
#include "CharacterSelectUI.generated.h"

UENUM(Blueprintable)
enum class ECharacterSelectState : uint8 {
	None = 0,
	Character = 1,
	Chroma = 2,
	LockedIn = 3,
	Ready = 4
};

DECLARE_MULTICAST_DELEGATE_OneParam(FOnSelectStateChange, ECharacterSelectState NewSate)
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

	bool RandomSelect(class URandomSelectButton* RandButton, FVector2D location, int PlayerIndex, class UCharacterSelectButton*& SelectedCharater);

	UFUNCTION()
	void DoneWithPlayer(bool IsDone, class ACharacterSelectPawn* Pawn);

	void SetCharacterClass(int PlayerIndex);

	void UpdateSelectState(int PlayerIndex, ECharacterSelectState NewState);

	ECharacterSelectState FindNextState(int PlayerIndex, bool IsIncreasing);
public:
	void LockInCharacter(int PlayerIndex, bool IsLockedIn);

	UFUNCTION(BlueprintCallable)
	bool SelectCharacterInt(int PlayerIndex, class UCharacterSelectButton*& SelectedCharater);

	UFUNCTION(BlueprintCallable)
	bool DeselectCharacterInt(int PlayerIndex);

	UFUNCTION(BlueprintCallable, BlueprintPure)
	bool GetAreBothLockedIn() { return SelectStates[0] == ECharacterSelectState::LockedIn && (SelectStates[1] == ECharacterSelectState::LockedIn || SelectType == EGameType::Online); }

	UFUNCTION(BlueprintImplementableEvent)
	void FinishCharacterSelect();

	UFUNCTION(BlueprintCallable)
	void MoveHoverInt(int PlayerIndex, FVector2D MoveBy);

	UFUNCTION(BlueprintPure)
	bool GetPlayerLockinStatus(int PlayerIndex);

	bool GetIsConfirmVisiable();

	UFUNCTION(BlueprintCallable)
	void RemoveConfirmWidget(int PlayerIndex);

	ECharacterSelectState GetSelectState(int PlayerIndex) { return SelectStates[PlayerIndex]; }

	void UpdateOnePlayerSelectState(int PlayerIndex, ECharacterSelectState NewState);

	void UpdateAllPlayerSelectStates(ECharacterSelectState NewState);

	void FinishedWithCharacterSelect();

	FOnSelectStateChange GetDelegate(int PlayerIndex);
public:
	class ACharacterChromaManager* ChromaManager;

protected:

	TArray<FOnSelectStateChange> SelectUpdatesDelegates;

	UPROPERTY(BlueprintReadWrite, meta = (BindWidget))
	class UGridPanel* CharacterGrid;

	UPROPERTY(BlueprintReadWrite, meta = (BindWidget))
	class UCharacterSelectDisplay* Character1Display;


	UPROPERTY(BlueprintReadWrite, meta = (BindWidget))
	class UCharacterSelectDisplay* Character2Display;

	TArray<class UCharacterSelectDisplay*> Displays = { Character1Display, Character2Display };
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


	UPROPERTY(EditDefaultsOnly, Category = "Subclasse Refrences")
	TSubclassOf<class UCharacterSelectConfirm> ConfirmWidgetClass;

	UPROPERTY(BlueprintReadOnly)
	class UCharacterSelectConfirm* ConfirmWidget;

	UPROPERTY(EditDefaultsOnly, Category = "Subclasse Refrences")
	TSubclassOf<class ACharacterSelectPawn> PlayerToSpawn;

	UPROPERTY(EditDefaultsOnly, Category = "Subclasse Refrences")
	TSubclassOf<class UCharacterChromaSelect> ChromaSelectClass;

	TArray<ECharacterSelectState> SelectStates;

private:
	
};
