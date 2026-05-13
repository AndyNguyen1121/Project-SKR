// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/CharacterSelectUI.h"
#include "Components/GridPanel.h"
#include "Components/GridSlot.h"
#include "UI/CharacterSelectButton.h"
#include "UI/PlayerCharacterHover.h"
#include "Blueprint/WidgetTree.h"
#include "Kismet/KismetMathLibrary.h"
#include "UI/CharacterSelectDisplay.h"
#include "Game/GameInstance/FightingGameInstance.h"
#include "Kismet/GameplayStatics.h"
#include "UI/CharacterSelectConfirm.h"
#include "PlayerController/FightingPlayerController.h"




void UCharacterSelectUI::NativeConstruct() {
	Super::NativeConstruct();

	GameInstance = Cast<UFightingGameInstance>(UGameplayStatics::GetGameInstance(GetWorld()));
	SelectType = Cast<AFightingGameState>(UGameplayStatics::GetGameState(GetWorld()))->GetGameType();

	ConfirmWidget = CreateWidget<UCharacterSelectConfirm>(GetWorld(), ConfirmWidgetClass);
	BothCharacterLockedIn = false;
	

	for (UWidget* child : CharacterGrid->GetAllChildren()) {
		UCharacterSelectButton* CharBut = Cast<UCharacterSelectButton>(child);

		if (CharBut != nullptr ) {
			UGridSlot* cSlot = Cast<UGridSlot>(CharBut->Slot);
			FVector2D ButtonPos = { (double)cSlot->GetColumn(), (double)cSlot->GetRow()};

			if (!CharacterButtonList.Contains(ButtonPos)) {
				CharacterButtonList.Add(ButtonPos, CharBut);

				MinGridPos = { ButtonPos.X < MinGridPos.X ? ButtonPos.X : MinGridPos.X, ButtonPos.Y < MinGridPos.Y ? ButtonPos.Y : MinGridPos.Y };
				MaxGridPos = { ButtonPos.X > MaxGridPos.X ? ButtonPos.X : MaxGridPos.X, ButtonPos.Y > MaxGridPos.Y ? ButtonPos.Y : MaxGridPos.Y };

				
			}
			//GEngine->AddOnScreenDebugMessage(-1, 10.0f, FColor::Red, FString::Printf(TEXT("Name: %s"), *(CharBut->GetFName().ToString())));
			//GEngine->AddOnScreenDebugMessage(-1, 10.0f, FColor::Red, FString::Printf(TEXT("Grid Pos Value (%f, %f)\n"), ButtonPos.X, ButtonPos.Y));
		}
		
	}
	//GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Green, FString::Printf(TEXT("Min Value (%f, %f)"), MinGridPos.X, MinGridPos.Y));
	
	//UCharacterSelectButton* temp;
	GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Orange, FString::Printf(TEXT("Enum Value: %s"), *UEnum::GetValueAsString(SelectType)));
	if (SelectType == EGameType::Online) {
		GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Green, FString::Printf(TEXT("Online")));
		NumberOfPlayers = 1;
		Character2Display->SetVisibility(ESlateVisibility::Hidden);
	}
	else {
		GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Emerald, FString::Printf(TEXT("Any other")));
	}

	for (size_t i = 0; i < NumberOfPlayers; i++) {

		FString name = FString::Printf(TEXT("Players%iHover"), i);
		UPlayerCharacterHover* hover = WidgetTree->ConstructWidget<UPlayerCharacterHover>(UPlayerCharacterHover::StaticClass(), FName(*FString::Printf(TEXT("Player%iHover"), i)));
		Players.Add(hover);
		UGridSlot* c = CharacterGrid->AddChildToGrid(hover, 0, 0);
		c->SetLayer(1);
		hover->LoadCharacterHoverData(c, DefaultTexture, i % 2 == 1 ? TopHalfTexture : BottomHalfTexture, PlayerHoverColors[i]);
		hover->MoveHover();
		hover->SetPlayerIndex(i);
		LoadPlayerDisplayData(i);
	}
	
	CheckAllOverlap();
}

void UCharacterSelectUI::MoveHoverInt(int PlayerIndex, FVector2D MoveBy)
{
	UPlayerCharacterHover* hover = Players[PlayerIndex];
	if (hover == nullptr) { GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Green, FString::Printf(TEXT("Not Valid"))); return; }
	if (hover->IsLockedIn()) { GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Green, FString::Printf(TEXT("Not Valid")));return; }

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

	LoadPlayerDisplayData(PlayerIndex);
}

bool UCharacterSelectUI::SelectCharacterInt(int PlayerIndex, UCharacterSelectButton*& SelectedCharater)
{
	UPlayerCharacterHover* hover = Players[PlayerIndex];
	if (hover == nullptr) { return false; }
	if(BothCharacterLockedIn) { 
		SelectedCharater = hover->GetSelectedCharacter(); 
		ConfirmWidget->FinishedCharacterSelect();
		//GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Purple, FString::Printf(TEXT("P1 Chose: %s"), *Controllers[0]->ChosenCharacter->GetFName().ToString()));
		return true;
	}
	if (hover->IsLockedIn()) { SelectedCharater = hover->GetSelectedCharacter(); return true; }
	if (CharacterButtonList.Contains(hover->GetPosition())) {
		if (URandomSelectButton* rand = Cast<URandomSelectButton>(CharacterButtonList[hover->GetPosition()])) {
			return RandomSelect(rand, hover->GetPosition(), PlayerIndex, SelectedCharater);
		}

		SelectedCharater = CharacterButtonList[hover->GetPosition()];
		hover->SetSelectedCharacter(SelectedCharater);
		LockInCharacter(hover->GetPlayerIndex(), true);
		//GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Red, FString::Printf(TEXT("Character %s"), *CharacterButtonList[hover->GetPosition()]->GetCharacter()->GetFName().ToString()));
		GameInstance->Server_SetPlayerCharacterByIndex(PlayerIndex, CharacterButtonList[hover->GetPosition()]->GetCharacter());

		return true;
	}
	return false;
}

bool UCharacterSelectUI::DeselectCharacterInt(int PlayerIndex)
{
	UPlayerCharacterHover* hover = Players[PlayerIndex];
	if (hover == nullptr) { return false; }
	
	if (!hover->IsLockedIn()) { return false; }

	hover->SetSelectedCharacter(nullptr);
	LockInCharacter(hover->GetPlayerIndex(), false);
	return true;
}



bool UCharacterSelectUI::GetPlayerLockinStatus(int PlayerIndex)
{
	return Players[PlayerIndex]->IsLockedIn();
}

void UCharacterSelectUI::CheckAllOverlap(int StartIndex)
{
	if (Players.Num() > StartIndex+1) {
		for (size_t i = 1; i < Players.Num(); i++) {
			Players[StartIndex]->CheckOverlap(Players[i]);
		}
	}
}

void UCharacterSelectUI::LoadPlayerDisplayData(int PlayerIndex)
{
	if (PlayerIndex == 0) {
		Character1Display->LoadData(CharacterButtonList[Players[PlayerIndex]->GetPosition()]->GetName());
	}
	else if (PlayerIndex == 1) {
		Character2Display->LoadData(CharacterButtonList[Players[PlayerIndex]->GetPosition()]->GetName());
	}
}

void UCharacterSelectUI::LockInCharacter(int PlayerIndex, bool IsLockedIn)
{
	if (BothCharacterLockedIn) {
		if (IsLockedIn) {
			BothCharacterLockedIn = false;
			ConfirmWidget->RemoveFromParent();
		}
		else {
			ConfirmWidget->FinishedCharacterSelect();
			return;
		}
	}

	if (PlayerIndex == 0) {
		GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Emerald, FString::Printf(TEXT("Player 1 Lock In"))); 
		Character1Display->SetLockedInStatus(IsLockedIn);
	}
	else if (PlayerIndex == 1) {
		GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Emerald, FString::Printf(TEXT("Player 2 Lock In"))); 
		Character2Display->SetLockedInStatus(IsLockedIn);
	}

	if (Character1Display->GetIsLockedIn() && (Character2Display->GetIsLockedIn() || SelectType == EGameType::Online)) {
		GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Orange, FString::Printf(TEXT("Finish Character Select"))); 
		BothCharacterLockedIn = true;
		ConfirmWidget->AddToViewport();
		FinishCharacterSelect();
	}
}

bool UCharacterSelectUI::RandomSelect(URandomSelectButton* RandButton, FVector2D location, int PlayerIndex, class UCharacterSelectButton*& SelectedCharater)
{
	FVector2D randLocation = {(float) UKismetMathLibrary::RandomIntegerInRange(MinGridPos.X, MaxGridPos.X), (float)UKismetMathLibrary::RandomIntegerInRange(MinGridPos.Y, MaxGridPos.Y) };

	while (randLocation.X == location.X && randLocation.Y == location.Y)
	{
		randLocation = { (float)UKismetMathLibrary::RandomIntegerInRange(MinGridPos.X, MaxGridPos.X), (float)UKismetMathLibrary::RandomIntegerInRange(MinGridPos.Y, MaxGridPos.Y) };
	}

	Players[PlayerIndex]->OverrideHoverLocation(randLocation);
	CheckAllOverlap();
	LoadPlayerDisplayData(PlayerIndex);

	SelectedCharater = CharacterButtonList[randLocation];
	Players[PlayerIndex]->SetSelectedCharacter(SelectedCharater);
	LockInCharacter(PlayerIndex, true);

	return true;
}


