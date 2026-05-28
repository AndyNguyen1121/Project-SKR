// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/CharacterSelect/CharacterSelectUI.h"
#include "Components/GridPanel.h"
#include "Components/GridSlot.h"
#include "UI/CharacterSelect/CharacterSelectButton.h"
#include "UI/CharacterSelect/PlayerCharacterHover.h"
#include "Blueprint/WidgetTree.h"
#include "Kismet/KismetMathLibrary.h"
#include "UI/CharacterSelect/CharacterSelectDisplay.h"
#include "Game/GameInstance/FightingGameInstance.h"
#include "Kismet/GameplayStatics.h"
#include "UI/CharacterSelect/CharacterSelectConfirm.h"
#include "PlayerController/FightingPlayerController.h"
#include "GameFramework/InputDeviceLibrary.h"
#include "UI/CharacterSelect/CharacterSelectPawn.h"
#include "TimerManager.h"
#include "UI/CharacterSelect/CharacterChromaManager.h"




void UCharacterSelectUI::NativeConstruct() {
	Super::NativeConstruct();

	//CharacterGrid->GetC
	GameInstance = Cast<UFightingGameInstance>(UGameplayStatics::GetGameInstance(GetWorld()));
	SelectType = Cast<AFightingGameState>(UGameplayStatics::GetGameState(GetWorld()))->GetGameType();
	Displays = { Character1Display, Character2Display };

	//Cast<AFightingGameState>(UGameplayStatics::GetGameState(GetWorld()))->OnGameStateChange.AddDynamic();

	ConfirmWidget = CreateWidget<UCharacterSelectConfirm>(GetWorld(), ConfirmWidgetClass);

	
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
	
	ChromaManager = GetWorld()->SpawnActor<ACharacterChromaManager>(ACharacterChromaManager::StaticClass());

	
	for (size_t i = 0; i < NumberOfPlayers; i++) {
		

		FString name = FString::Printf(TEXT("Players%iHover"), i);
		UPlayerCharacterHover* hover = WidgetTree->ConstructWidget<UPlayerCharacterHover>(UPlayerCharacterHover::StaticClass(), FName(*FString::Printf(TEXT("Player%iHover"), i)));
		Players.Add(hover);
		UGridSlot* c = CharacterGrid->AddChildToGrid(hover, 0, 0);
		c->SetLayer(1);
		hover->LoadCharacterHoverData(c, DefaultTexture, i % 2 == 1 ? TopHalfTexture : BottomHalfTexture, PlayerHoverColors[i]);
		hover->MoveHover();
		hover->SetPlayerIndex(i);

		SelectUpdatesDelegates.Add(FOnSelectStateChange());

		ChromaManager->AddChromaSelect(Displays[i]->GetChromaSelectDisplay());
		
		SelectStates.Add(ECharacterSelectState::None);
		Displays[i]->SetDelegateRef(SelectUpdatesDelegates[i]);
		
		//Displays[i]->ChromaSelectDisplay->SetVisibility(ESlateVisibility::Collapsed);
		LoadPlayerDisplayData(i);
		ChromaManager->HideSelector(i);
	}

	
	CheckAllOverlap();
	

	//GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Purple, FString::Printf(TEXT("Player 1 Platform %i, Player 2 Platform %i"), GameInstance->GetControllerPlatform(0).GetInternalId(), GameInstance->GetControllerPlatform(1).GetInternalId()));

	GetWorld()->GetTimerManager().SetTimerForNextTick([this]() {

		//for (size_t i = 0; i < NumberOfPlayers; i++) {
			//if (Displays[i]->GetChromaSelectDisplay()) {
				//ChromaManager->AddChromaSelect(Displays[i]->GetChromaSelectDisplay());
			//}
		//}

		if (GameInstance->GetControllerPlatform(0).GetInternalId() == -1 && GameInstance->GetControllerPlatform(1).GetInternalId() == -1) {
			//GEngine->AddOnScreenDebugMessage(-1, 10.0f, FColor::Red, FString::Printf(TEXT("both negative")));
			GameInstance->Server_SetControllerPlatform(0, FPlatformUserId::CreateFromInternalId(0));
			GameInstance->Server_SetControllerPlatform(1, FPlatformUserId::CreateFromInternalId(1));
		}
		
		SelectType = Cast<AFightingGameState>(UGameplayStatics::GetGameState(GetWorld()))->GetGameType();

		FActorSpawnParameters params;
		ACharacterSelectPawn* Player1Pawn;
		ACharacterSelectPawn* Player2Pawn;
		FInputModeGameAndUI mode;

		UGameplayStatics::CreatePlayerFromPlatformUser(GetWorld(), GameInstance->GetControllerPlatform(0));
		/*if (UGameplayStatics::CreatePlayerFromPlatformUser(GetWorld(), GameInstance->GetControllerPlatform(0))) {
			GEngine->AddOnScreenDebugMessage(-1, 10.0f, FColor::Red, FString::Printf(TEXT("Can't Spawn p1")));
		}*/
		
		Player1Pawn = GetWorld()->SpawnActor<ACharacterSelectPawn>(PlayerToSpawn, FTransform(), params);
		Player1Pawn->Number = 0;
		Player1Pawn->UI = this;
		UGameplayStatics::GetPlayerControllerFromPlatformUser(GetWorld(), GameInstance->GetControllerPlatform(0))->Possess(Player1Pawn);
		UGameplayStatics::GetPlayerControllerFromPlatformUser(GetWorld(), GameInstance->GetControllerPlatform(0))->SetInputMode(mode);

		switch (SelectType)
		{
		case EGameType::Local:

			UGameplayStatics::CreatePlayerFromPlatformUser(GetWorld(), GameInstance->GetControllerPlatform(1));
			/*if (UGameplayStatics::CreatePlayerFromPlatformUser(GetWorld(), GameInstance->GetControllerPlatform(1))) {
				GEngine->AddOnScreenDebugMessage(-1, 10.0f, FColor::Red, FString::Printf(TEXT("Can't Spawn p1")));
			}*/

			Player2Pawn = GetWorld()->SpawnActor<ACharacterSelectPawn>(PlayerToSpawn, FTransform(), params);
			Player2Pawn->Number = 1;
			Player2Pawn->UI = this;
			if (GameInstance->GetControllerPlatform(1) == -1) {
				GameInstance->Server_SetControllerPlatform(1, FPlatformUserId::CreateFromInternalId(1));
			}
			UGameplayStatics::GetPlayerControllerFromPlatformUser(GetWorld(), GameInstance->GetControllerPlatform(1))->Possess(Player2Pawn);
			UGameplayStatics::GetPlayerControllerFromPlatformUser(GetWorld(), GameInstance->GetControllerPlatform(1))->SetInputMode(mode);
			break;
		case EGameType::Training:
			Player1Pawn->OnDoneWithPlayer.BindDynamic(this, &UCharacterSelectUI::DoneWithPlayer);

			break;
		case EGameType::Online:
			Displays[1]->ChangeChromaDisplay(ESlateVisibility::Hidden);
			if (Players.Num() > 1) {
				UPlayerCharacterHover* toDelete = Players[1];
				Players.RemoveAt(1);
				//toDelete->RemoveFromParent();
				CharacterGrid->RemoveChild(toDelete);
				Players[0]->ToggleTexture(false);
			}
			break;
		default:
			GEngine->AddOnScreenDebugMessage(-1, 10.0f, FColor::Red, FString::Printf(TEXT("Can't Spawn set up")));
			break;
		}
		
		});
	UpdateAllPlayerSelectStates(ECharacterSelectState::Character);
	
}

void UCharacterSelectUI::MoveHoverInt(int PlayerIndex, FVector2D MoveBy)
{
	UPlayerCharacterHover* hover = Players[PlayerIndex];
	if (hover == nullptr) { GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Green, FString::Printf(TEXT("Not Valid"))); return; }
	//if (hover->IsLockedIn()) { GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Green, FString::Printf(TEXT("Not Valid")));return; }


	switch (GetSelectState(PlayerIndex))
	{
	case ECharacterSelectState::Character:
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

		//ChromaManager->LoadChromaInfo(PlayerIndex, );
		break;
	case ECharacterSelectState::Chroma:
		//GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Green, FString::Printf(TEXT("Moving")));

		ChromaManager->MoveSelect(PlayerIndex, (MoveBy.X + MoveBy.Y));
		ChromaManager->UpdateDisplay(PlayerIndex);
		break;
	default:
		break;
	}
	
}

bool UCharacterSelectUI::SelectCharacterInt(int PlayerIndex, UCharacterSelectButton*& SelectedCharater)
{
	UPlayerCharacterHover* hover = Players[PlayerIndex];
	if (hover == nullptr) { return false; }
	/*if (BothCharacterLockedIn) {
		SelectedCharater = hover->GetSelectedCharacter(); 
		ConfirmWidget->FinishedCharacterSelect();
		return true;
	}*/
	if (SelectStates[PlayerIndex] == ECharacterSelectState::LockedIn) { SelectedCharater = hover->GetSelectedCharacter(); return true; }
	if (CharacterButtonList.Contains(hover->GetPosition())) {
		if (URandomSelectButton* rand = Cast<URandomSelectButton>(CharacterButtonList[hover->GetPosition()])) {
			return RandomSelect(rand, hover->GetPosition(), PlayerIndex, SelectedCharater);
		}

		SelectedCharater = CharacterButtonList[hover->GetPosition()];
		hover->SetSelectedCharacter(SelectedCharater);
		
		SetCharacterClass(PlayerIndex);
		LockInCharacter(hover->GetPlayerIndex(), true);
		
		//GameInstance->Server_SetPlayerCharacterByIndex(PlayerIndex, CharacterButtonList[hover->GetPosition()]->GetCharacter());
		return true;
	}
	return false;
}

bool UCharacterSelectUI::DeselectCharacterInt(int PlayerIndex)
{
	UPlayerCharacterHover* hover = Players[PlayerIndex];
	if (hover == nullptr || SelectStates[PlayerIndex] == ECharacterSelectState::Character) { return false; }
	
	//if (!hover->IsLockedIn()) { return false; }

	hover->SetSelectedCharacter(nullptr);
	LockInCharacter(hover->GetPlayerIndex(), false);
	return true;
}



bool UCharacterSelectUI::GetPlayerLockinStatus(int PlayerIndex)
{
	return Players[PlayerIndex]->IsLockedIn();
}

bool UCharacterSelectUI::GetIsConfirmVisiable()
{
	return ConfirmWidget->IsVisible();
}

void UCharacterSelectUI::RemoveConfirmWidget(int PlayerIndex)
{
	ConfirmWidget->RemoveFromParent();
	DeselectCharacterInt(PlayerIndex);
}

void UCharacterSelectUI::UpdateOnePlayerSelectState(int PlayerIndex, ECharacterSelectState NewState)
{
	UpdateSelectState(PlayerIndex, NewState);
}

void UCharacterSelectUI::UpdateAllPlayerSelectStates(ECharacterSelectState NewState)
{
	for (size_t i = 0; i < SelectStates.Num(); i++) {
		UpdateSelectState(i, NewState);
	}
}

void UCharacterSelectUI::FinishedWithCharacterSelect()
{
	/*if (GetAreBothLockedIn() && !ConfirmWidget->IsVisible()) {
		//GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Orange, FString::Printf(TEXT("Finish Character Select"))); 
		//BothCharacterLockedIn = true;
		UpdateAllPlayerSelectStates(ECharacterSelectState::Ready);
		ConfirmWidget->AddToViewport();
		//FinishCharacterSelect();
	}*/
	//else if (GetAreBothLockedIn() && ConfirmWidget->IsVisible()) {
		//FinishCharacterSelect();
	GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Emerald, FString::Printf(TEXT("Selecting")));
	ConfirmWidget->FinishedCharacterSelect();

	//UGameplayStatics::OpenLevelBySoftObjectPtr(GetWorld(), LevelToOpen);
		//ConfirmWidget->DoneWithCharacterSelect();
		//ConfirmWidget->RemoveFromParent();
	//}
}

FOnSelectStateChange UCharacterSelectUI::GetDelegate(int PlayerIndex)
{
	return SelectUpdatesDelegates[PlayerIndex];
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

	UCharacterSelectButton* button = CharacterButtonList[Players[PlayerIndex]->GetPosition()];
	
	Displays[PlayerIndex]->LoadData(button->GetName(), button->GetPortait());

	
	ChromaManager->LoadChromaInfo(PlayerIndex, button->GetChromas(), button->GetCharacter());


	//GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Red, FString::Printf(TEXT("chromas size %i"), button->GetChromas().Num()));
}

void UCharacterSelectUI::LockInCharacter(int PlayerIndex, bool IsLockedIn)
{
	ECharacterSelectState state = FindNextState(PlayerIndex, IsLockedIn);
	if (state == ECharacterSelectState::Chroma && !ChromaManager->GetIsSelectValid(PlayerIndex)) {
		state = IsLockedIn? ECharacterSelectState::LockedIn : ECharacterSelectState::Character;
		//UCharacterSelectButton* b;
		//SelectCharacterInt(PlayerIndex, b);
		DeselectCharacterInt(PlayerIndex);
		//Displays[PlayerIndex]->ChangeChromaDisplay(ESlateVisibility::Collapsed);
	}
	

	UpdateSelectState(PlayerIndex, state);


	/*else if (!IsLockedIn) {
		if (state == ECharacterSelectState::Chroma && !ChromaManager->GetIsSelectValid(PlayerIndex)) {
			state = ECharacterSelectState::Character;
		}
		//Displays[PlayerIndex]->ChangeChromaDisplay(ESlateVisibility::Collapsed);
	}
	else if(IsLockedIn) {
		if (!ChromaManager->GetIsSelectValid(PlayerIndex)) {
			//GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Yellow, FString::Printf(TEXT("Setting to Lock in")));

			

			UCharacterSelectButton* b;
			SelectCharacterInt(PlayerIndex, b);
			//Displays[PlayerIndex]->ChangeChromaDisplay(ESlateVisibility::Collapsed);
			//FinishedWithCharacterSelect();
		}
	}*/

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

void UCharacterSelectUI::DoneWithPlayer(bool IsDone, ACharacterSelectPawn* Pawn) {
	Pawn->Number = IsDone ? 1 : 0;
	if (!IsDone) {
		DeselectCharacterInt(0);
	}
	
}

void UCharacterSelectUI::SetCharacterClass(int PlayerIndex)
{
	GameInstance->Server_SetPlayerCharacterByIndex(PlayerIndex, CharacterButtonList[Players[PlayerIndex]->GetPosition()]->GetCharacter());
	/*if (Players[0]->GetPosition() == Players[1]->GetPosition()) {
		//GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Cyan, FString::Printf(TEXT("Second Color")));
		UCharacterSelectButton* b = CharacterButtonList[Players[PlayerIndex]->GetPosition()];
		if (b->GetChromas().Num() >= 1)
			GameInstance->Server_SetPlayerChromaByIndex(1, b->GetChromas()[1]);
		else 
			GameInstance->Server_SetPlayerChromaByIndex(1, b->GetChromas()[0]);
		GameInstance->Server_SetPlayerChromaByIndex(0, b->GetChromas()[0]);
		//GameInstance->Server_SetPlayerChromaByIndex(0, CharacterButtonList[Players[0]->GetPosition()]->GetCharacter());
	}*/
	
}

void UCharacterSelectUI::UpdateSelectState(int PlayerIndex, ECharacterSelectState NewState)
{
	if (PlayerIndex >= NumberOfPlayers) { return; }

	
	Displays[PlayerIndex]->ChangeChromaDisplay(NewState == ECharacterSelectState::Chroma ? ESlateVisibility::Visible : ESlateVisibility::Collapsed);
	
	SelectStates[PlayerIndex] = NewState;
	SelectUpdatesDelegates[PlayerIndex].Broadcast(NewState);

	if (GetAreBothLockedIn() && NewState != ECharacterSelectState::Ready) {
		UpdateAllPlayerSelectStates(ECharacterSelectState::Ready);
		ConfirmWidget->AddToViewport();
		FinishCharacterSelect();
		//UpdateSelectState(PlayerIndex, ECharacterSelectState::Ready);
	}
}

ECharacterSelectState UCharacterSelectUI::FindNextState(int PlayerIndex, bool IsIncreasing)
{
	if (SelectStates[PlayerIndex] == ECharacterSelectState::Ready) { return ECharacterSelectState::Chroma; }
	return (ECharacterSelectState)((int)(SelectStates[PlayerIndex]) + (IsIncreasing ? 1 : -1));
}



