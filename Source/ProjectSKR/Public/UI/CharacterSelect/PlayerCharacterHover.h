// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/Image.h"
#include "PlayerCharacterHover.generated.h"


/**
 * 
 */
UCLASS(Blueprintable)
class PROJECTSKR_API UPlayerCharacterHover : public UImage
{
	GENERATED_BODY()
	
public:
	UFUNCTION(BlueprintPure, BlueprintCallable, BlueprintGetter)
	class UGridSlot* GetGridSlot();

	UFUNCTION(BlueprintPure, BlueprintCallable, BlueprintGetter)
	FVector2D GetPosition() { return Position; };

	UFUNCTION(BlueprintCallable, BlueprintSetter)
	void SetPosition(FVector2D Pos) { Position = Pos; }

	UFUNCTION(BlueprintCallable)
	void MoveHover();

	UFUNCTION(BlueprintCallable)
	void ToggleTexture(bool IsOverlap);

	UFUNCTION(BlueprintCallable)
	void CheckOverlap(UPlayerCharacterHover* OtherHover);

	UFUNCTION(BlueprintPure, BlueprintCallable, BlueprintGetter)
	bool IsLockedIn() { return SelectCharacter != nullptr; }

	UFUNCTION(BlueprintCallable, BlueprintGetter)
	class UCharacterSelectButton* GetSelectedCharacter() { return SelectCharacter; }

	UFUNCTION(BlueprintCallable)
	void SetSelectedCharacter(class UCharacterSelectButton* Select) { SelectCharacter = Select; }

	
	UFUNCTION(BlueprintCallable)
	void LoadCharacterHoverData(class UGridSlot* gridSlot, UTexture2D* normal, UTexture2D* overlap, FColor color);

	UFUNCTION(BlueprintPure, BlueprintCallable, BlueprintGetter)
	int GetPlayerIndex() { return PlayerIndex; }

	void SetPlayerIndex(int index) { PlayerIndex = index; }

	void OverrideHoverLocation(FVector2D NewLocation);

	void LoadNewTextures(UTexture2D* Normal, UTexture2D* Overlap, int Scale = 1);

protected:
	UPROPERTY(BlueprintReadOnly, BlueprintGetter = GetGridSlot)
	class UGridSlot* GridSlot;

	UPROPERTY(BlueprintReadWrite, EditAnywhere, BlueprintGetter = GetPosition, BlueprintSetter = SetPosition)
	FVector2D Position = { 1, 0 };

	UPROPERTY(BlueprintReadOnly, EditAnywhere)
	FSlateBrush NormalBrush;

	UPROPERTY(BlueprintReadOnly, EditAnywhere)
	FSlateBrush OverlapBrush;

	UPROPERTY(BlueprintReadWrite, BlueprintGetter = GetSelectedCharacter)
	class UCharacterSelectButton* SelectCharacter = nullptr;

	UPROPERTY(BlueprintReadOnly, BlueprintGetter = GetPlayerIndex)
	int PlayerIndex = -1;

	FWidgetTransform DefaultTransform;

};
