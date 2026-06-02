// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/Menus/StartMenu.h"
#include "UI/Menus/StartMainPawn.h"
#include "Game/GameInstance/FightingGameInstance.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/InputDeviceLibrary.h"
#include "Game/GameState/FightingGameState.h"
#include "GameFramework/InputDeviceSubsystem.h"
#include "GameFramework/PlayerController.h"
#include "UI/Menus/MainMenu.h"
#include "TimerManager.h"





void UStartMenu::NativeConstruct()
{
	Super::NativeConstruct();

	Cast<AFightingGameState>(UGameplayStatics::GetGameState(GetWorld()))->UpdateGameState(EGameState::Menu);

	UFightingGameInstance* in = Cast<UFightingGameInstance>(UGameplayStatics::GetGameInstance(GetWorld()));
	if (in->SavedGameState != EGameState::None && in->GetControllerPlatform(0) != -1) {
		//CompleteSelect(in->GetControllerPlatform(0));
	}

	
	
	
	GetWorld()->GetTimerManager().SetTimerForNextTick([this]() {
		TArray<FPlatformUserId> ConnectedDevices;
		int32 DeviceCount = UInputDeviceLibrary::GetAllActiveUsers(ConnectedDevices);
		FActorSpawnParameters Params;
		FInputModeGameAndUI mode;

		mode.SetLockMouseToViewportBehavior(EMouseLockMode::LockAlways);
		mode.SetWidgetToFocus(this->GetAccessibleWidget());
		mode.SetHideCursorDuringCapture(true);


		//GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Cyan, FString::Printf(TEXT("Found %i Controllers"), DeviceCount));
		for (size_t i = 0; i < DeviceCount && i < 4; i++) {
			AStartMainPawn* pawn = GetWorld()->SpawnActor<AStartMainPawn>(PawnClass, FTransform(), Params);
			//pawn->PlatformID = FPlatformUserId::CreateFromInternalId(i);
			pawn->PlatformID = ConnectedDevices[i];
			pawn->OnComplete.BindDynamic(this, &UStartMenu::CompleteSelect);
			UGameplayStatics::CreatePlayerFromPlatformUser(GetWorld(), pawn->PlatformID);
			LocalControllers.Add(UGameplayStatics::GetPlayerControllerFromID(GetWorld(), pawn->PlatformID));

			LocalControllers[i]->Possess(pawn);

			LocalControllers[i]->SetInputMode(mode);
			GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Cyan, FString::Printf(TEXT("Found %i Controllers"), DeviceCount));
		}
		});
	
}

void UStartMenu::CompleteSelect(FPlatformUserId id, APlayerController* con)
{
	UGameplayStatics::GetPlayerController(GetWorld(), 0)->GetLocalPlayer()->SetPlatformUserId(id);
	
	/*for (size_t i = LocalControllers.Num(); i > i; i--) {
		if (LocalControllers[i]->GetPlatformUserId() != id) {
			APlayerController* con = LocalControllers[i];
			LocalControllers.RemoveAt(i);
			con->Destroy();
		}
	}*/

	Menu = CreateWidget<UMainMenu>(GetWorld(), MainMenuWidget);
	Menu->SetPlayerCon(UGameplayStatics::GetPlayerControllerFromID(GetWorld(), id));
	Menu->AddToViewport();

	RemoveFromParent();
	//Destruct();
}
