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
#include "Math/UnrealMathUtility.h"
#include "Game/GameState/MenusFightingGameState.h"
//#include "Components/GridSlot.h"




void UCharacterSelectUI::NativeConstruct() {
	Super::NativeConstruct();

	GameInstance = Cast<UFightingGameInstance>(UGameplayStatics::GetGameInstance(GetWorld()));
	SelectType = Cast<AFightingGameState>(UGameplayStatics::GetGameState(GetWorld()))->GetGameType();
	Displays = { Character1Display, Character2Display };

	ConfirmWidget = CreateWidget<UCharacterSelectConfirm>(GetWorld(), ConfirmWidgetClass);

	
	for (UWidget* child : CharacterGrid->GetAllChildren()) {
		UCharacterSelectButton* CharBut = Cast<UCharacterSelectButton>(child);

		if (CharBut != nullptr) {
			UGridSlot* cSlot = Cast<UGridSlot>(CharBut->Slot);
			FVector2D ButtonPos = { (double)cSlot->GetColumn(), (double)cSlot->GetRow()};

			if (!CharacterButtonList.Contains(ButtonPos)) {
				CharacterButtonList.Add(ButtonPos, CharBut);

				MinGridPos = { ButtonPos.X < MinGridPos.X ? ButtonPos.X : MinGridPos.X, ButtonPos.Y < MinGridPos.Y ? ButtonPos.Y : MinGridPos.Y };
				MaxGridPos = { ButtonPos.X > MaxGridPos.X ? ButtonPos.X : MaxGridPos.X, ButtonPos.Y > MaxGridPos.Y ? ButtonPos.Y : MaxGridPos.Y };		
			}
		}		
	}
	
	ChromaManager = GetWorld()->SpawnActor<ACharacterChromaManager>(ACharacterChromaManager::StaticClass());

	
	for (size_t i = 0; i < NumberOfPlayers; i++) {
		

		UPlayerCharacterHover* hover = WidgetTree->ConstructWidget<UPlayerCharacterHover>(UPlayerCharacterHover::StaticClass(), FName(*FString::Printf(TEXT("Player%iHover"), i)));
		Players.Add(hover);
		UGridSlot* c = CharacterGrid->AddChildToGrid(hover, 0, 0);
		c->SetLayer(1);
		hover->LoadCharacterHoverData(c, RandomHover.NormalBrush, i % 2 == 1 ? RandomHover.TopBrush : RandomHover.BottomBrush, PlayerHoverColors[i]);
		//MoveHoverInt(i, FVector2D(1,0));
		hover->MoveHover();
		hover->SetPlayerIndex(i);

		SelectUpdatesDelegates.Add(FOnSelectStateChange());

		ChromaManager->AddChromaSelect(Displays[i]->GetChromaSelectDisplay());
		ChromaManager->GetSelector(i)->SetDelegateRef(SelectUpdatesDelegates[i]);
		
		SelectStates.Add(ECharacterSelectState::None);
		Displays[i]->SetDelegateRef(SelectUpdatesDelegates[i]);
		hover->GetGridSlot()->SetPadding(Cast<UGridSlot>(CharacterButtonList[{1, 0}]->Slot)->GetPadding());

		UCharacterSelectButton* button = CharacterButtonList[Players[i]->GetPosition()];

		Displays[i]->LoadData(button->GetName(), button->GetPortait());

	}

	
	CheckAllOverlap();
	


	GetWorld()->GetTimerManager().SetTimerForNextTick([this]() {

		if (GameInstance->GetControllerPlatform(0).GetInternalId() == -1) {
			//GEngine->AddOnScreenDebugMessage(-1, 10.0f, FColor::Red, FString::Printf(TEXT("both negative")));
			GameInstance->Server_SetControllerPlatform(0, GameInstance->GetControllerPlatform(2));
		}
		if (GameInstance->GetControllerPlatform(1).GetInternalId() == -1) {
			GameInstance->Server_SetControllerPlatform(1, FPlatformUserId::CreateFromInternalId(1));
		}
		Cast<AFightingGameState>(UGameplayStatics::GetGameState(GetWorld()))->GetGameType();

		FActorSpawnParameters params;
		ACharacterSelectPawn* Player1Pawn;
		ACharacterSelectPawn* Player2Pawn;
		FInputModeGameAndUI mode;
		mode.ShouldFlushInputOnViewportFocus();

		//UGameplayStatics::CreatePlayerFromPlatformUser(GetWorld(), GameInstance->GetControllerPlatform(0));
		
		Player1Pawn = GetWorld()->SpawnActor<ACharacterSelectPawn>(PlayerToSpawn, FTransform(), params);
		Player1Pawn->Number = 0;
		Player1Pawn->UI = this;
		UGameplayStatics::GetPlayerControllerFromPlatformUser(GetWorld(), GameInstance->GetControllerPlatform(0))->Possess(Player1Pawn);
		UGameplayStatics::GetPlayerControllerFromPlatformUser(GetWorld(), GameInstance->GetControllerPlatform(0))->SetInputMode(mode);

		switch (SelectType)
		{
		case EGameType::Local:
			UGameplayStatics::CreatePlayerFromPlatformUser(GetWorld(), GameInstance->GetControllerPlatform(1));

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
				CharacterGrid->RemoveChild(toDelete);
				Players[0]->ToggleTexture(false);
			}
			break;
		default:
			//GEngine->AddOnScreenDebugMessage(-1, 10.0f, FColor::Red, FString::Printf(TEXT("Can't Spawn set up")));
			break;
		}
		
		});
	UpdateAllPlayerSelectStates(ECharacterSelectState::Character);
	
}

bool UCharacterSelectUI::SelectCharacterInt(int PlayerIndex, UCharacterSelectButton*& SelectedCharater)
{
	UPlayerCharacterHover* hover = Players[PlayerIndex];
	if (hover == nullptr) { return false; }
	
	if (CharacterButtonList.Contains(hover->GetPosition())) {
		if (URandomSelectButton* rand = Cast<URandomSelectButton>(CharacterButtonList[hover->GetPosition()])) {
			return RandomSelect(rand, hover->GetPosition(), PlayerIndex, SelectedCharater);
		}

		SelectedCharater = CharacterButtonList[hover->GetPosition()];
		hover->SetSelectedCharacter(SelectedCharater);
		
		SetCharacterClass(PlayerIndex);
		LockInCharacter(hover->GetPlayerIndex(), true);
		
		return true;
	}
	return false;
}

bool UCharacterSelectUI::DeselectCharacterInt(int PlayerIndex)
{
	UPlayerCharacterHover* hover = Players[PlayerIndex];
	if (hover == nullptr || SelectStates[PlayerIndex] == ECharacterSelectState::Character) { return false; }

	hover->SetSelectedCharacter(nullptr);
	LockInCharacter(hover->GetPlayerIndex(), false);
	return true;
}



void UCharacterSelectUI::MoveHoverInt(int PlayerIndex, FVector2D MoveBy)
{
	//GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Green, FString::Printf(TEXT("Moving")));
	UPlayerCharacterHover* hover = Players[PlayerIndex];
	if (hover == nullptr) { GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Green, FString::Printf(TEXT("Not Valid"))); return; }

	switch (GetSelectState(PlayerIndex))
	{
	case ECharacterSelectState::Character:
		FVector2D comboPos = { (double)FMath::WrapExclusive<int>((hover->GetPosition().X + MoveBy.X), MinGridPos.X, (MaxGridPos.X + 1)), 0 };
		hover->SetPosition(comboPos);
			
		if (Cast<URandomSelectButton>(CharacterButtonList[comboPos])) {
			hover->LoadNewTextures(RandomHover.NormalBrush, PlayerIndex % 2 == 1 ? RandomHover.TopBrush : RandomHover.BottomBrush, CharacterButtonList[comboPos]->GetRenderTransform().Scale.X);
		}
		else {
			hover->LoadNewTextures(NormalHover.NormalBrush, PlayerIndex % 2 == 1 ? NormalHover.TopBrush : NormalHover.BottomBrush, CharacterButtonList[comboPos]->GetRenderTransform().Scale.X);
		}

		hover->MoveHover();
		hover->GetGridSlot()->SetPadding(Cast<UGridSlot>(CharacterButtonList[comboPos]->Slot)->GetPadding());

		CheckAllOverlap();

		LoadPlayerDisplayData(PlayerIndex);

		break;
	case ECharacterSelectState::Chroma:
		ChromaManager->MoveSelect(PlayerIndex, (MoveBy.X + MoveBy.Y));
		ChromaManager->UpdateDisplay(PlayerIndex);
		break;
	default:
		break;
		}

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
	SelectStates[PlayerIndex == 1? 0 : 1] = ECharacterSelectState::LockedIn;
	//SelectStates[1] = ECharacterSelectState::LockedIn;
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
	if (SelectType == EGameType::Training) {
		GameInstance->Server_SetControllerPlatform(0, GameInstance->GetControllerPlatform(0));
		GameInstance->Server_SetControllerPlatform(1, FPlatformUserId::CreateFromInternalId( -1));
	}
	ConfirmWidget->FinishedCharacterSelect();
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

	if (SelectStates[PlayerIndex] != ECharacterSelectState::None) {
		//ChromaManager->LoadChromaInfo(PlayerIndex, button->GetChromas(), button->GetCharacter());
		ChromaManager->LoadChromaInfo(PlayerIndex, button->GetCharacter());
	}

}

void UCharacterSelectUI::LockInCharacter(int PlayerIndex, bool IsLockedIn)
{
	LoadPlayerDisplayData(PlayerIndex);
	if (!IsLockedIn && SelectStates[PlayerIndex] == ECharacterSelectState::Chroma) {
		ChromaManager->ResetChromaData(PlayerIndex);
	}
	ECharacterSelectState state = FindNextState(PlayerIndex, IsLockedIn);
	if (state == ECharacterSelectState::Chroma && !ChromaManager->GetIsSelectValid(PlayerIndex)) {
		state = IsLockedIn? ECharacterSelectState::LockedIn : ECharacterSelectState::Character;
		if (!IsLockedIn) {
			UpdateSelectState(PlayerIndex, state);
			DeselectCharacterInt(PlayerIndex);
			return;
		}
	}
	
	UpdateSelectState(PlayerIndex, state);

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
}

void UCharacterSelectUI::UpdateSelectState(int PlayerIndex, ECharacterSelectState NewState)
{
	if (PlayerIndex >= NumberOfPlayers) { return; }

	
	SelectStates[PlayerIndex] = NewState;
	SelectUpdatesDelegates[PlayerIndex].Broadcast(NewState);

	Displays[PlayerIndex]->ChangeChromaDisplay(NewState == ECharacterSelectState::Chroma ? ESlateVisibility::Visible : ESlateVisibility::Collapsed);

	if (GetAreBothLockedIn() && NewState != ECharacterSelectState::Ready) {
		UpdateAllPlayerSelectStates(ECharacterSelectState::Ready);
		ConfirmWidget->AddToViewport();
		FinishCharacterSelect();
	}
}

ECharacterSelectState UCharacterSelectUI::FindNextState(int PlayerIndex, bool IsIncreasing)
{
	if (SelectStates[PlayerIndex] == ECharacterSelectState::Ready) { return ECharacterSelectState::Chroma; }
	return (ECharacterSelectState)((int)(SelectStates[PlayerIndex]) + (IsIncreasing ? 1 : -1));
}



