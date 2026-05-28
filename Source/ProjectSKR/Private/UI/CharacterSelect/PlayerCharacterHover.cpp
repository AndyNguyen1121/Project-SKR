// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/CharacterSelect/PlayerCharacterHover.h"
#include "Components/GridSlot.h"
#include "UI/CharacterSelect/CharacterSelectButton.h"


UGridSlot* UPlayerCharacterHover::GetGridSlot() {
	if (GridSlot == nullptr) {
		GridSlot = Cast<UGridSlot>(this->Slot);
	}
	return GridSlot;
}

void UPlayerCharacterHover::MoveHover()
{
	if (IsLockedIn()) { return; }
	if (GridSlot == nullptr) {
		GridSlot = Cast<UGridSlot>(this->Slot);
	}
	GridSlot->SetColumn(Position.X);
	GridSlot->SetRow(Position.Y);
}

void UPlayerCharacterHover::ToggleTexture(bool IsOverlap)
{
	if (!OverlapBrush.IsSet() || !NormalBrush.IsSet()) { return; }
	if (IsOverlap) {
		this->SetBrush(OverlapBrush);
	}
	else {
		this->SetBrush(NormalBrush);
	}
}

void UPlayerCharacterHover::CheckOverlap(UPlayerCharacterHover* OtherHover)
{
	ToggleTexture(OtherHover->GetPosition() == Position);
	OtherHover->ToggleTexture(OtherHover->GetPosition() == Position);

}

void UPlayerCharacterHover::LoadCharacterHoverData(UGridSlot* gridSlot, UTexture2D* normal, UTexture2D* overlap, FColor color)
{
	if (gridSlot == nullptr) {
		GridSlot = Cast<UGridSlot>(this->Slot);
	}
	else {
		GridSlot = gridSlot;
	}

	DefaultTransform = GetRenderTransform();

	NormalBrush.SetResourceObject(normal);
	NormalBrush.ImageSize = FVector2D( normal->GetSizeX(), normal->GetSizeY() );
	NormalBrush.TintColor = color;

	OverlapBrush.SetResourceObject(overlap);
	OverlapBrush.ImageSize = FVector2D(overlap->GetSizeX(), overlap->GetSizeY());
	OverlapBrush.TintColor = color;

	SetBrush(NormalBrush);
}

void UPlayerCharacterHover::OverrideHoverLocation(FVector2D NewLocation)
{
	Position = NewLocation;

	MoveHover();
}

void UPlayerCharacterHover::LoadNewTextures(UTexture2D* Normal, UTexture2D* Overlap, int Scale)
{
	SetRenderScale(FVector2D(Scale, 1));

	NormalBrush.SetResourceObject(Normal);
	NormalBrush.ImageSize = FVector2D(Normal->GetSizeX(), Normal->GetSizeY());

	OverlapBrush.SetResourceObject(Overlap);
	OverlapBrush.ImageSize = FVector2D(Overlap->GetSizeX(), Overlap->GetSizeY());

	SetBrush(NormalBrush);

}
