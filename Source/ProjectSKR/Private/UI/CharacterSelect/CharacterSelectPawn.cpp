// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/CharacterSelect/CharacterSelectPawn.h"
#include "Game/GameState/FightingGameState.h"
#include "UI/CharacterSelect/CharacterChromaManager.h"
#include "Game/GameState/MenusFightingGameState.h"


// Sets default values
ACharacterSelectPawn::ACharacterSelectPawn()
{
 	// Set this pawn to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

// Called when the game starts or when spawned
void ACharacterSelectPawn::BeginPlay()
{
	Super::BeginPlay();
	
	if (AFightingGameState* state = Cast<AFightingGameState>(UGameplayStatics::GetGameState(GetWorld()))) {
		GameState = state;
	}
	if (MenuState) {
		MenuState->AddUIController(this);
	}
}


void ACharacterSelectPawn::DoneWithPlayer(bool isDone, ACharacterSelectPawn* pawn)
{
	OnDoneWithPlayer.ExecuteIfBound(isDone, pawn);
}

void ACharacterSelectPawn::AssignBinds(UEnhancedInputComponent* PlayerInput)
{
	Super::AssignBinds(PlayerInput);

	PlayerInput->BindAction(MoveRightAction, ETriggerEvent::Started, this, &ACharacterSelectPawn::MoveRight);
	PlayerInput->BindAction(MoveLeftAction, ETriggerEvent::Started, this, &ACharacterSelectPawn::MoveLeft);
	PlayerInput->BindAction(MoveDownAction, ETriggerEvent::Started, this, &ACharacterSelectPawn::MoveDown);
	PlayerInput->BindAction(MoveUpAction, ETriggerEvent::Started, this, &ACharacterSelectPawn::MoveUp);
}

void ACharacterSelectPawn::ConfirmSelect(const FInputActionValue& Value)
{
	Super::ConfirmSelect(Value);
	
	UCharacterSelectButton* b;
	switch (UI->GetSelectState(Number))
	{
	case ECharacterSelectState::Character:
		UI->LockInCharacter(Number, true);
		break;
	case ECharacterSelectState::Chroma: 
		UI->ChromaManager->SelectColor(Number);
		UI->SelectCharacterInt(Number, b);
		OnDoneWithPlayer.ExecuteIfBound(true, this);
		break;
	case ECharacterSelectState::Ready:
		if (MenuState) {
			if (MenuState->GetGameType() == EGameType::Online) {
				MenuState->ChangeMenuState(EMenuSatus::ServerBrowser);
				return;
			}
			if(MenuState->GetGameType() == EGameType::Training) {
				Number = 0;
			}
		}
		UI->FinishedWithCharacterSelect();
		break;
	default:
		break;
	}
	
}

void ACharacterSelectPawn::BackSelect(const FInputActionValue& Value)
{
	//GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Cyan, FString::Printf(TEXT("Backing")));

	MenuState->PlaySound(BackSound);

	switch (UI->GetSelectState(Number))
	{
	case ECharacterSelectState::Character:
		UI->RemoveFromParent();
		switch (GameState->GetGameType())
		{
		case EGameType::Online:
			if (MenuState) {
				MenuState->ChangeMenuState(EMenuSatus::MainMenu);
			}
			else 
				UGameplayStatics::OpenLevelBySoftObjectPtr(GetWorld(), OnlinePrevious);

			break;
		case EGameType::Local:
			if (MenuState) {
				MenuState->ChangeMenuState(EMenuSatus::ControllerSelect);
			}
			else 
				UGameplayStatics::OpenLevelBySoftObjectPtr(GetWorld(), PreviousLevel);
			break;
		case EGameType::Training:
			if (MenuState) {
				MenuState->ChangeMenuState(EMenuSatus::MainMenu);
			}
			else {
				UGameplayStatics::OpenLevelBySoftObjectPtr(GetWorld(), TrainingPrevious);
			}
			OnDoneWithPlayer.ExecuteIfBound(false, this);
			break;
		default:
			break;
		}
		break;
	case ECharacterSelectState::Chroma:
		UI->LockInCharacter(Number, false);
		break;
	case ECharacterSelectState::LockedIn:
		UI->LockInCharacter(Number, false);
		break;
	case ECharacterSelectState::Ready:
		UI->RemoveConfirmWidget(Number);
		break;
	default:
		break;
	}
	

}

void ACharacterSelectPawn::MoveRight(const FInputActionValue& Value)
{
	//GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Green, FString::Printf(TEXT("Moving")));
	if(UI)
	UI->MoveHoverInt(Number, { 1,0 });
}

void ACharacterSelectPawn::MoveLeft(const FInputActionValue& Value)
{
	if(UI)
	UI->MoveHoverInt(Number, { -1,0 });
}

void ACharacterSelectPawn::MoveUp(const FInputActionValue& Value)
{
	//UI->MoveHoverInt(Number, { 1, 0 });
	//UI->MoveHoverInt(Number, { 0,1 });
}

void ACharacterSelectPawn::MoveDown(const FInputActionValue& Value)
{
	//UI->MoveHoverInt(Number, { 0,-1 });
	//UI->MoveHoverInt(Number, { 0,-1 });
}


