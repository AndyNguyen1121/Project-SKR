// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/CharacterSelectUI.h"
#include "Components/GridPanel.h"
#include "Components/GridSlot.h"
#include "UI/CharacterSelectButton.h"
#include "UI/PlayerCharacterHover.h"
#include "Blueprint/WidgetTree.h"
#include "UI/CharacterSelectDisplay.h"

void UCharacterSelectUI::NativeConstruct() {
	Super::NativeConstruct();

	//CharacterGrid->GetC

	for (UWidget* child : CharacterGrid->GetAllChildren()) {
		UCharacterSelectButton* CharBut = Cast<UCharacterSelectButton>(child);

		if (CharBut != nullptr ) {
			UGridSlot* cSlot = Cast<UGridSlot>(CharBut->Slot);
			FVector2D ButtonPos = { (double)cSlot->GetColumn(), (double)cSlot->GetRow()};

			if (!CharacterButtonList.Contains(ButtonPos)) {
				//CharBut->SetGr
				/*CharacterButtonList.Add(CharBut->GetGridPos(), CharBut);

				MinGridPos = { CharBut->GetGridPos().X < MinGridPos.X ? CharBut->GetGridPos().X : MinGridPos.X, CharBut->GetGridPos().Y < MinGridPos.Y ? CharBut->GetGridPos().Y : MinGridPos.Y };
				MaxGridPos = { CharBut->GetGridPos().X > MaxGridPos.X ? CharBut->GetGridPos().X : MaxGridPos.X, CharBut->GetGridPos().Y > MaxGridPos.Y ? CharBut->GetGridPos().Y : MaxGridPos.Y };*/

				CharacterButtonList.Add(ButtonPos, CharBut);

				MinGridPos = { ButtonPos.X < MinGridPos.X ? ButtonPos.X : MinGridPos.X, ButtonPos.Y < MinGridPos.Y ? ButtonPos.Y : MinGridPos.Y };
				MaxGridPos = { ButtonPos.X > MaxGridPos.X ? ButtonPos.X : MaxGridPos.X, ButtonPos.Y > MaxGridPos.Y ? ButtonPos.Y : MaxGridPos.Y };

				
			}
			//GEngine->AddOnScreenDebugMessage(-1, 10.0f, FColor::Red, FString::Printf(TEXT("Name: %s"), *(CharBut->GetFName().ToString())));
			//GEngine->AddOnScreenDebugMessage(-1, 10.0f, FColor::Red, FString::Printf(TEXT("Grid Pos Value (%f, %f)\n"), ButtonPos.X, ButtonPos.Y));
		}
		
	}
	//GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Green, FString::Printf(TEXT("Min Value (%f, %f)"), MinGridPos.X, MinGridPos.Y));

	/*UGridSlot* slot1 = Cast<UGridSlot>(P1Hover->Slot);

	if (slot1 != nullptr) {
		P1Slot = slot1;
		MoveSlot(P1Slot, P1Pos);
	}
	*/
	for (size_t i = 0; i < NumberOfPlayers; i++) {

		FString name = FString::Printf(TEXT("Players%iHover"), i);
		UPlayerCharacterHover* hover = WidgetTree->ConstructWidget<UPlayerCharacterHover>(UPlayerCharacterHover::StaticClass(), FName(*FString::Printf(TEXT("Player%iHover"), i)));
		Players.Add(hover);
		UGridSlot* c = CharacterGrid->AddChildToGrid(hover, 0, 0);
		c->SetLayer(1);
		hover->LoadCharacterHoverData(c, DefaultTexture, i % 2 == 1 ? TopHalfTexture : BottomHalfTexture, PlayerHoverColors[i]);
		hover->MoveHover();
		hover->SetPlayerIndex(i);
	}
	
	CheckAllOverlap();
	//Player1Hover->LoadCharacterHoverData(nullptr, DefaultTexture, BottomHalfTexture, PlayerHoverColors[0]);
	//Player2Hover->LoadCharacterHoverData(nullptr, DefaultTexture, TopHalfTexture, PlayerHoverColors[1]);

	//Player2Hover->MoveHover();
}

void UCharacterSelectUI::MoveHover(UPlayerCharacterHover* hover, FVector2D MoveBy)
{
	if (hover == nullptr) { GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Green, FString::Printf(TEXT("Not Valid"))); return; }
	if (hover->IsLockedIn()) { return; }

	FVector2D comboPos = hover->GetPosition() + MoveBy;
	if (comboPos.X > MaxGridPos.X || comboPos.Y > MaxGridPos.Y) {
		hover->SetPosition({ comboPos.X > MaxGridPos.X ? MinGridPos.X : comboPos.X, comboPos.Y > MaxGridPos.Y ? MinGridPos.Y : comboPos.Y });
	}
	else if (comboPos.X < MinGridPos.X || comboPos.Y < MinGridPos.Y) {
		hover->SetPosition({ comboPos.X < MinGridPos.X ? MaxGridPos.X : comboPos.X, comboPos.Y < MinGridPos.Y ? MaxGridPos.Y : comboPos.Y });
	}
	else {
		hover->SetPosition(comboPos);
	}

	hover->MoveHover();

	CheckAllOverlap();

	if (hover->GetPlayerIndex() == 0) {
		Character1Display->LoadData(CharacterButtonList[hover->GetPosition()]->GetName());
	}

	//Player1Hover->CheckOverlap(Player2Hover);
}

void UCharacterSelectUI::MoveHoverInt(int PlayerIndex, FVector2D MoveBy)
{
	UPlayerCharacterHover* hover = Players[PlayerIndex];
	if (hover == nullptr) { GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Green, FString::Printf(TEXT("Not Valid"))); return; }
	if (hover->IsLockedIn()) { return; }

	FVector2D comboPos = hover->GetPosition() + MoveBy;
	if (comboPos.X > MaxGridPos.X || comboPos.Y > MaxGridPos.Y) {
		hover->SetPosition({ comboPos.X > MaxGridPos.X ? MinGridPos.X : comboPos.X, comboPos.Y > MaxGridPos.Y ? MinGridPos.Y : comboPos.Y });
	}
	else if (comboPos.X < MinGridPos.X || comboPos.Y < MinGridPos.Y) {
		hover->SetPosition({ comboPos.X < MinGridPos.X ? MaxGridPos.X : comboPos.X, comboPos.Y < MinGridPos.Y ? MaxGridPos.Y : comboPos.Y });
	}
	else {
		hover->SetPosition(comboPos);
	}

	hover->MoveHover();

	CheckAllOverlap();

	if (PlayerIndex == 0) {
		Character1Display->LoadData(CharacterButtonList[hover->GetPosition()]->GetName());
	}
}

bool UCharacterSelectUI::SelectCharacter(UPlayerCharacterHover* hover, UCharacterSelectButton*& SelectedCharater)
{
	if (hover->IsLockedIn()) { SelectedCharater = hover->GetSelectedCharacter(); return true; }
	if (CharacterButtonList.Contains(hover->GetPosition())) {
		SelectedCharater = CharacterButtonList[hover->GetPosition()];
		hover->SetSelectedCharacter(SelectedCharater);
		if (hover->GetPlayerIndex() == 0) {
			Character1Display->SetLockedInStatus(true);
		}
		return true;
	}
	return false;
}

bool UCharacterSelectUI::DeselectCharacter(UPlayerCharacterHover* hover)
{
	if (!hover->IsLockedIn()) { return false; }

	hover->SetSelectedCharacter(nullptr);
	if (hover->GetPlayerIndex() == 0) {
		Character1Display->SetLockedInStatus(false);
	}
	return true;
}

void UCharacterSelectUI::CheckAllOverlap(int StartIndex)
{
	if (Players.Num() > StartIndex+1) {
		for (size_t i = 1; i < Players.Num(); i++) {
			Players[StartIndex]->CheckOverlap(Players[i]);
		}
	}
}

/*void UCharacterSelectUI::MovePlayer1Hover(FVector2D MoveBy)
{
	FVector2D comboPos = P1Pos + MoveBy;
	if (comboPos.X > MaxGridPos.X || comboPos.Y > MaxGridPos.Y) {
		P1Pos = { comboPos.X > MaxGridPos.X ? MinGridPos.X : comboPos.X, comboPos.Y > MaxGridPos.Y ? MinGridPos.Y : comboPos.Y };
	}
	else if (comboPos.X < MinGridPos.X || comboPos.Y < MinGridPos.Y) {
		P1Pos = { comboPos.X < MinGridPos.X ? MaxGridPos.X : comboPos.X, comboPos.Y < MinGridPos.Y ? MaxGridPos.Y : comboPos.Y };
	}
	else {
		P1Pos = comboPos;
	}

	MoveSlot(P1Slot, P1Pos);
}


void UCharacterSelectUI::MovePlayer2Hover(FVector2D MoveBy)
{
}

void UCharacterSelectUI::MoveSlot(UGridSlot* ToMove, FVector2D Pos)
{
	ToMove->SetColumn(Pos.X);
	ToMove->SetRow(Pos.Y);
}*/
