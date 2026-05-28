// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/CharacterSelect/CharacterSelectPawn.h"
#include "Game/GameState/FightingGameState.h"
#include "UI/CharacterSelect/CharacterChromaManager.h"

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
		//GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Yellow, FString::Printf(TEXT("Selecting")));

		UI->ChromaManager->SelectColor(Number);
		UI->SelectCharacterInt(Number, b);
		//UI->LockInCharacter(Number, true);
		OnDoneWithPlayer.ExecuteIfBound(true, this);
		break;
	case ECharacterSelectState::Ready:
		GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Yellow, FString::Printf(TEXT("Going to other level")));

		UI->FinishedWithCharacterSelect();
		break;
	default:
		break;
	}
	
}

void ACharacterSelectPawn::BackSelect(const FInputActionValue& Value)
{

	switch (UI->GetSelectState(Number))
	{
	case ECharacterSelectState::Character:
		switch (GameState->GetGameType())
		{
		case EGameType::Online:
			if (!UI->GetPlayerLockinStatus(0))
				UGameplayStatics::OpenLevelBySoftObjectPtr(GetWorld(), OnlinePrevious);
			break;
		case EGameType::Local:
			if (!UI->GetPlayerLockinStatus(Number))
				UGameplayStatics::OpenLevelBySoftObjectPtr(GetWorld(), PreviousLevel);
			break;
		case EGameType::Training:
			if (!UI->GetPlayerLockinStatus(0))
				UGameplayStatics::OpenLevelBySoftObjectPtr(GetWorld(), TrainingPrevious);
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
		if (UI->GetSelectState(Number) == ECharacterSelectState::Ready) {
			UI->LockInCharacter(Number, false);
		}
		break;
	default:
		break;
	}
	

}

void ACharacterSelectPawn::MoveRight(const FInputActionValue& Value)
{
	UI->MoveHoverInt(Number, { 1,0 });
}

void ACharacterSelectPawn::MoveLeft(const FInputActionValue& Value)
{
	UI->MoveHoverInt(Number, { -1,0 });
}

void ACharacterSelectPawn::MoveUp(const FInputActionValue& Value)
{
	UI->MoveHoverInt(Number, { 0,1 });
}

void ACharacterSelectPawn::MoveDown(const FInputActionValue& Value)
{
	UI->MoveHoverInt(Number, { 0,-1 });
}

/*
void ACharacterSelectPawn::OnSelectStateUpdate(ECharacterSelectState NewState) {

}

void ACharacterSelectPawn::SetDelegateRef(FOnSelectStateChange& CallBack) {

}*/
/*
// Called every frame
void ACharacterSelectPawn::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void ACharacterSelectPawn::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);

	//GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Green, FString::Printf(TEXT("Binding")));

	APlayerController* PlayerController = Cast<APlayerController>(GetController());

	if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PlayerController->GetLocalPlayer())) {
		//GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Green, FString::Printf(TEXT("Sub")));
		Subsystem->ClearAllMappings();
		Subsystem->AddMappingContext(InputMapping, 0);
	}
}*/



