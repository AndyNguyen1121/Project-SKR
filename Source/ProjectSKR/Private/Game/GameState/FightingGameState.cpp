// Fill out your copyright notice in the Description page of Project Settings.


#include "Game/GameState/FightingGameState.h"
#include "UI/Menus/RematchWidget.h"
#include "Characters/CharacterActionManager.h"
#include "UI/HUD/ComboDisplay.h"
#include "Characters/FightingCharacter.h"
#include "Net/UnrealNetwork.h"
#include "ProjectSKR/DebugMacros.h"
#include "UI/HUD/BattleUI.h"
#include "Kismet/GameplayStatics.h"
#include "Characters/CharacterInputManager.h"
#include "Game/GameInstance/FightingGameInstance.h"
#include "UI/Menus/RematchPawn.h"
#include "TimerManager.h"
#include "UI/CharacterSelect/CharacterChromaSelect.h"
#include "Game/GameManagers/FightingResetManager.h"




AFightingGameState::AFightingGameState()
{
	PrimaryActorTick.bCanEverTick = true;
	CurrentGameState = EGameState::WaitingForConnection;
	bCanThrowBreak = true;
	ThrowBreakCooldown = 0.25f;
}

AFightingCharacter* AFightingGameState::GetPlayerOne()
{
	return Player1;
}

AFightingCharacter* AFightingGameState::GetPlayerTwo()
{
	return Player2;
}

void AFightingGameState::UpdateGameState(EGameState NewState)
{
	//GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Emerald, FString::Printf(TEXT("Updating")));
	//GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Emerald, FString::Printf(TEXT("Current State: %s\nNew State: %s"), *UEnum::GetValueAsString(CurrentGameState), *UEnum::GetValueAsString(NewState))); //, *UEnum::GetValueAsString<EGameState>(NewState) 
	if (NewState == CurrentGameState) { return; }
	CurrentGameState = NewState;
	OnGameStateChange.Broadcast(CurrentGameState);
	
	
	switch (NewState)
	{
	case EGameState::Playing:
		IsRunning = true;
		//ChangeCharacterInput(true);
		break;
	case EGameState::Menu:
		//ChangeCharacterInput(false);
		IsRunning = false;
		break;
	case EGameState::PreRound:
		//ChangeCharacterInput(false);
		IsRunning = false;
		break;
	case EGameState::WaitingForConnection:
		//ChangeCharacterInput(false);
		IsRunning = false;
		break;
	case EGameState::Paused:
		IsRunning = false;
		break;
	case EGameState::Super:
		IsRunning = false;
		break;
	case EGameState::EndRound:
		IsRunning = false;
		//HandleRematch();
	default:
		break;
	}
}

void AFightingGameState::JoinPlayer(APlayerController* Controller)
{
	if (!IsValid(PlayerControllerOne))
	{	
		//GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Purple, FString::Printf(TEXT("Player 1")));

		PlayerControllerOne = Controller;
		if (Controller->HasAuthority())
			OnRep_PlayerJoined();
	}
	else 
	{
		//GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Yellow, FString::Printf(TEXT("Player 2")));

		PlayerControllerTwo = Controller;
		if (Controller->HasAuthority())
			OnRep_PlayerJoined();
	}
	//else { return; }

	if (instance == nullptr) {
		instance = Cast<UFightingGameInstance>(UGameplayStatics::GetGameInstance(GetWorld()));
	}
	
	ResetManager = Cast<AFightingResetManager>(UGameplayStatics::GetActorOfClass(GetWorld(), AFightingResetManager::StaticClass()));

	//&& (!IsValid(Player1) || !IsValid(Player2))

	if (IsValid(ResetManager) ) {
		if (GameType == EGameType::Training || (IsValid(PlayerControllerOne) && IsValid(PlayerControllerTwo))) {
			RoundStartManager();
		}
		return;
	}

	APawn* Pawn = Controller->GetPawnOrSpectator();
	if (!Pawn)
	{
		return;
	}
	
	AFightingCharacter* CurrentFightingCharacter = nullptr;

	if (!Player1)
	{
		if (AFightingCharacter* FightingCharacter = Cast<AFightingCharacter>(Pawn))
		{
			CurrentFightingCharacter = FightingCharacter;
			Player1 = FightingCharacter;
			if (Controller->HasAuthority())
				OnRep_PlayerJoined();
			if (instance->GetChromaData(0).IsValidCharacterChroma()) {
				Player1->SetChromaInfo(instance->GetChromaData(0));
			}
		}
	}
	else if (!Player2)
	{
		if (AFightingCharacter* FightingCharacter = Cast<AFightingCharacter>(Pawn))
		{
			CurrentFightingCharacter = FightingCharacter;
			Player2 = FightingCharacter;
			if (Controller->HasAuthority())
				OnRep_PlayerJoined();
			if (instance->GetChromaData(1).IsValidCharacterChroma()) {
				Player2->SetChromaInfo(instance->GetChromaData(1));
			}
		}
	}

	
	if (Player1 && Player2) {
		HandlePlayerJoined();
	}
}

void AFightingGameState::SetGameType(EGameType gametype)
{
	GameType = gametype;
}

void AFightingGameState::RoundStartManager()
{
	//Will impement something like this so we can wait until both players have character info for online
	/*if (!IsValid(PlayerControllerOne) || !IsValid(PlayerControllerTwo)) {
		GetWorldTimerManager().SetTimerForNextTick([this]() {
			RoundStartManager();
			});
		return;
	}*/
	ResetManager->SpawnPlayers(Player1, Player2);
	PlayerControllerOne->Possess(Player1);
	PlayerControllerTwo->Possess(Player2);
	PlayerControllerOne->GetLocalPlayer()->SetPlatformUserId(instance->GetControllerPlatform(0));
	PlayerControllerTwo->GetLocalPlayer()->SetPlatformUserId(instance->GetControllerPlatform(1));

	if (Player1 && Player2) {
		HandlePlayerJoined();
	}

	if (instance->SavedGameType == EGameType::Training) {
		//Player2->UnPossessed();
	}
}

void AFightingGameState::Multicast_ActivateThrowBreaks_Implementation()
{
	if (IsValid(Player1))
	{
		Player1->CancelAnimMontage();
		Player1->GetActionManager()->Server_ReleaseFromGrab();
		Player1->GetActionManager()->ActivateThrowBreak();
	}
    
	if (IsValid(Player2))
	{
		Player2->CancelAnimMontage();
		Player2->GetActionManager()->Server_ReleaseFromGrab();
		Player2->GetActionManager()->ActivateThrowBreak();
	}
}


void AFightingGameState::OnRep_PlayerJoined()
{
	OnPlayerJoin.Broadcast();
	HandlePlayerJoined();
}

void AFightingGameState::HandlePlayerJoined()
{
	if (!Player1 || !Player2)
		return;
	
	AFightingCharacter* LocallyControlledPlayer = nullptr;
	if (IsValid(Player1) && Player1->IsLocallyControlled())
	{
		LocallyControlledPlayer = Player1;
	}
	else if (IsValid(Player2) && Player2->IsLocallyControlled())
	{
		LocallyControlledPlayer = Player2;
	}

	if (IsValid(Player1) && IsValid(Player2)) {
		//LocallyControlledPlayer->BattleUI->StartRoundTimer(RoundStartTime);
		//IsRunning = true;
		
		//if (ElapsedTime == 0) { 
			ElapsedTime = RoundStartTime; 
		UpdateGameState(EGameState::Playing);
		if (IsRunning)
		{
			DEBUG_ERR("Running")
		}
		else
		{
			DEBUG_ERR("Not Running")
		}
		if (GameType != EGameType::Online && IsValid(Player2->BattleUI)) {
			Player2->BattleUI->RemoveFromParent();
		}
	}

	if (!IsValid(LocallyControlledPlayer) || !IsValid(LocallyControlledPlayer->BattleUI)) {
		//HandleNoConUIConnection();
		return;
	}

	if (GameType != EGameType::Online) {
		LocallyControlledPlayer->BattleUI->RemoveFromParent();
	}

	// bind each player to client UI


	if (IsValid(Player1))
	{
		LocallyControlledPlayer->BattleUI->RegisterPlayer1(Player1);

	}

	if (IsValid(Player2))
	{
		LocallyControlledPlayer->BattleUI->RegisterPlayer2(Player2);
	}

}


void AFightingGameState::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(AFightingGameState, Player1)
	DOREPLIFETIME(AFightingGameState, Player2)
	DOREPLIFETIME(AFightingGameState, ElapsedTime)
	DOREPLIFETIME(AFightingGameState, bCanThrowBreak)
}

void AFightingGameState::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	//GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Purple, FString::Printf(TEXT("Is Ticking")));

	if (GameType != EGameType::Training && IsRunning && HasAuthority()) {
		ElapsedTime -= DeltaTime;
	}
}

void AFightingGameState::BeginDestroy()
{
	if (IsValid(instance)) {
		instance->SavedGameType = GameType;
		instance->SavedGameState = CurrentGameState;
	}
	
	//GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Purple, FString::Printf(TEXT("Being Destroyed")));

	Super::BeginDestroy();
}



void AFightingGameState::HandleRematch()
{
	if (GameType == EGameType::Online) { return; }
	UpdateGameState(EGameState::EndRound);
	URematchWidget* widget = CreateWidget<URematchWidget>(GetWorld(), RematchWidgetClass);
	widget->AddToViewport();

	
	APlayerController* p1 = UGameplayStatics::GetPlayerControllerFromPlatformUser(GetWorld(), Player1->GetPlatformUserId());
	APlayerController* p2 = UGameplayStatics::GetPlayerControllerFromPlatformUser(GetWorld(), Player2->GetPlatformUserId());

	//APlayerController* p1 = UGameplayStatics::GetPlayerController(GetWorld(), 0);
	//APlayerController* p2 = UGameplayStatics::GetPlayerController(GetWorld(), 1);


	FActorSpawnParameters params;

	ARematchPawn* pawn1 = GetWorld()->SpawnActor<ARematchPawn>(RematchPawn, FTransform(), params);
	ARematchPawn* pawn2 = GetWorld()->SpawnActor<ARematchPawn>(RematchPawn, FTransform(), params);

	pawn1->Rematch = widget;
	pawn2->Rematch = widget;

	FInputModeGameAndUI input;
	input.SetWidgetToFocus(widget->GetCachedWidget());
	input.ShouldFlushInputOnViewportFocus();

	if (IsValid(p1)) {
		//GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Orange, FString::Printf(TEXT("Valid p1")));
		//widget->SetControllerFocus(p1);
		p1->UnPossess();
		p1->Possess(pawn1);
		p1->SetInputMode(input);

		//p1->bShowMouseCursor = true;
	}

	if (IsValid(p2)) {
		//GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Orange, FString::Printf(TEXT("Valid p2")));

		//widget->SetControllerFocus(p2);
		p2->UnPossess();
		p2->Possess(pawn2);
		p2->SetInputMode(input);
		//p2->bShowMouseCursor = true;
	}
	
	
}

void AFightingGameState::ResetRound()
{
	ElapsedTime = RoundStartTime;
	GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Orange, FString::Printf(TEXT("Reset")));

	/*if (IsValid(Player1)) {
		Player1->BattleUI->SetMaxTime(RoundStartTime);
	}
	if (IsValid(Player2)) {
		Player2->BattleUI->SetMaxTime(RoundStartTime);
	}*/
	ResetManager->OnRoundReset.Broadcast();
}

void AFightingGameState::HandleNoConUIConnection()
{
	if (IsValid(Player1) && IsValid(Player2)) {
		if(!IsValid(Player1->BattleUI) && !IsValid(Player2->BattleUI)) {return;}

		AFightingCharacter* NonCon = IsValid(Player1->GetController()) ? Player2 : Player1;
		AFightingCharacter* HasCon = NonCon == Player1 ? Player2 : Player1;

		NonCon->BattleUI->RemoveFromParent();
			/*
		if (HasCon->BattleUI->IsCharacterRegister(0)) {
			HasCon->BattleUI->RegisterPlayer2(NonCon);
		}
		else if (HasCon->BattleUI->IsCharacterRegister(1)) {
			HasCon->BattleUI->RegisterPlayer1(NonCon);
		}*/
	}
}

void AFightingGameState::BeginPlay()
{
	Super::BeginPlay();

	instance = Cast<UFightingGameInstance>(UGameplayStatics::GetGameInstance(GetWorld()));

	//OnDestroyed.AddDynamic(this, &AFightingGameState::WhenDestroyed);
	
	if (instance->SavedGameType != EGameType::None) {
		GameType = instance->SavedGameType;
		//GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Purple, FString::Printf(TEXT("Saved: %s"), *UEnum::GetValueAsString(instance->SavedGameType)));
	}
	if(instance->SavedGameState != EGameState::None) {
		CurrentGameState = instance->SavedGameState;
	}
	
	//ResetManager = Cast<AFightingResetManager>(UGameplayStatics::GetActorOfClass(GetWorld(), AFightingResetManager::StaticClass()));
}

void AFightingGameState::ChangeCharacterInput_Implementation(bool IsEnabled)
{
	/*
	if (IsValid(Player1)) {
		Player1->CustomTimeDilation = IsEnabled ? 1 : 0;
		Player1->GetInputManager()->SetActive(IsEnabled);
	}
	if (IsValid(Player2)) {
		Player2->CustomTimeDilation = IsEnabled ? 1 : 0;
		Player2->GetInputManager()->SetActive(IsEnabled);
	}*/
}

void AFightingGameState::Server_ActivateThrowBreaks_Implementation()
{
	if (!bCanThrowBreak)
		return;

	bCanThrowBreak = false;
	Multicast_ActivateThrowBreaks();
	
	FTimerHandle TimerHandle;
	GetWorldTimerManager().SetTimer(
		TimerHandle,
		[this]() { bCanThrowBreak = true; },
	   ThrowBreakCooldown,
	   false
   );
}


AFightingCharacter* AFightingGameState::GetEnemyPlayer(const APawn* Player)
{
	if (!Cast<AFightingCharacter>(Player))
	{
		DEBUG_ERR("Tried to retrieve enemy but the object calling the function is not a fighting game character.")
		return nullptr;
	}
	
	if (Player == Player1)
	{
		return Player2;
	}
	else
	{
		return Player1;
	}
}

FVector AFightingGameState::GetDirectionToEnemy(const AFightingCharacter* Player)
{
	if (!IsValid(Player1) || !IsValid(Player2))
		return LastNonZeroDirectionToEnemy;
	
	AFightingCharacter* EnemyPlayer = Player == Player1 ? Player2 : Player1;

	FVector Direction = (EnemyPlayer->GetActorLocation() - Player->GetActorLocation());
	Direction.Z = 0;
	Direction.Normalize();

	if (Direction.IsNearlyZero())
		return LastNonZeroDirectionToEnemy;
	
	LastNonZeroDirectionToEnemy = Direction;
	return Direction;
}

float AFightingGameState::GetRoundTimePercent()
{
	return ElapsedTime/RoundStartTime;
}

