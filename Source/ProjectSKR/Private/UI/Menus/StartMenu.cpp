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
#include "Game/GameState/MenusFightingGameState.h"
#include <Blueprint/WidgetLayoutLibrary.h>



void UStartMenu::CompleteSelect(FPlatformUserId id, APlayerController* con)
{
	//UGameplayStatics::GetPlayerController(GetWorld(), id.GetInternalId())->GetLocalPlayer()->SetPlatformUserId(LocalControllers[0]->GetPlatformUserId());
	//UGameplayStatics::GetPlayerController(GetWorld(), 0)->GetLocalPlayer()
	//LocalControllers[0]->GetLocalPlayer()->SetPlatformUserId(id);

	/*for (size_t i = LocalControllers.Num(); i > i; i--) {
		if (LocalControllers[i]->GetPlatformUserId() != id) {
			LocalControllers[i]->Destroy();
		}
	}*/
	/*for (APlayerController* playCon : LocalControllers) {
		if(playCon != con)
			playCon->Destroy();
	}*/
	//GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Yellow, FString::Printf(TEXT("Ending id %i"), id.GetInternalId()));
	Cast<UFightingGameInstance>(UGameplayStatics::GetGameInstance(GetWorld()))->Server_SetControllerPlatform(0, id);

	Menu = CreateWidget<UMainMenu>(GetWorld(), MainMenuWidget);
	//if (!IsValid(Menu)) {
		//GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Red, FString::Printf(TEXT("no menu")));
	//}

	if (AMenusFightingGameState* state = Cast<AMenusFightingGameState>(UGameplayStatics::GetGameState(GetWorld()))) {
		state->AddUIController(con);
		//state->AddUIController(UGameplayStatics::GetPlayerControllerFromID(GetWorld(), id), 0);
		state->ChangeMenuState(EMenuSatus::MainMenu);
	}
	RemoveFromViewport();
	//UWidgetLayoutLibrary::RemoveAllWidgets(this);
	
	Menu->AddToViewport();
	Menu->SetPlayerCon(con);

	//RemoveFromParent();
	//if (!IsValid(Menu)) {
		//GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Red, FString::Printf(TEXT("no menu")));
	//}
	Destruct();
}



void UStartMenu::NativeConstruct()
{
	Super::NativeConstruct();

	Cast<AFightingGameState>(UGameplayStatics::GetGameState(GetWorld()))->UpdateGameState(EGameState::Menu);

	UFightingGameInstance* in = Cast<UFightingGameInstance>(UGameplayStatics::GetGameInstance(GetWorld()));
	if (in->SavedGameState != EGameState::None && in->GetControllerPlatform(0) != -1) {
		//CompleteSelect(in->GetControllerPlatform(0));
	}

	
		TArray<FPlatformUserId> ConnectedDevices;
		int32 DeviceCount = UInputDeviceLibrary::GetAllActiveUsers(ConnectedDevices);
		FActorSpawnParameters Params;
		FInputModeGameAndUI mode;

		mode.SetLockMouseToViewportBehavior(EMouseLockMode::LockAlways);
		mode.SetWidgetToFocus(this->GetAccessibleWidget());
		mode.SetHideCursorDuringCapture(true);


		//GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Cyan, FString::Printf(TEXT("Found %i Controllers"), DeviceCount));
		for (size_t i = 0; i < DeviceCount && i < 4; i++) {
			AStartMainPawn* pawn = GetWorld()->SpawnActor<AStartMainPawn>(PawnClass);
			//, FTransform(), Params
			//pawn->PlatformID = FPlatformUserId::CreateFromInternalId(i);
			pawn->PlatformID = ConnectedDevices[i];
			pawn->OnComplete.BindDynamic(this, &UStartMenu::CompleteSelect);
			UGameplayStatics::CreatePlayerFromPlatformUser(GetWorld(), pawn->PlatformID);
			LocalControllers.Add(UGameplayStatics::GetPlayerControllerFromID(GetWorld(), pawn->PlatformID));

			LocalControllers[i]->Possess(pawn);

			LocalControllers[i]->SetInputMode(mode);
		}

}



//GetWorld()->GetTimerManager().SetTimerForNextTick([this]() {
/*	TArray<FPlatformUserId> ConnectedDevices;
	int32 DeviceCount = UInputDeviceLibrary::GetAllActiveUsers(ConnectedDevices);

	if (ConnectedDevices.IsEmpty()) { GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Red, FString::Printf(TEXT("Not Valid Controllers"))); return; }
	FActorSpawnParameters Params;
	FInputModeGameAndUI mode;

	mode.SetLockMouseToViewportBehavior(EMouseLockMode::LockAlways);
	//mode.SetWidgetToFocus(GetAccessibleWidget());
	mode.SetHideCursorDuringCapture(true);

	//&& i < 4
	//GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Cyan, FString::Printf(TEXT("Found %i Controllers"), DeviceCount));
	for (size_t i = 0; i < DeviceCount; i++) {
		AStartMainPawn* pawn = GetWorld()->SpawnActor<AStartMainPawn>(PawnClass, FTransform(), Params);
		//
		//pawn->PlatformID = FPlatformUserId::CreateFromInternalId(i);
		LocalControllers.Add(UGameplayStatics::CreatePlayerFromPlatformUser(GetWorld(), ConnectedDevices[i]));
		pawn->PlatformID = ConnectedDevices[i];

		GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Cyan, FString::Printf(TEXT("Device %i at index %i"), ConnectedDevices[i].GetInternalId(), i));

		pawn->OnComplete.BindDynamic(this, &UStartMenu::CompleteSelect);
		//LocalControllers.Add(UGameplayStatics::GetPlayerControllerFromID(GetWorld(), pawn->PlatformID));

		LocalControllers[i]->Possess(pawn);
		//UGameplayStatics::GetPlayerControllerFromID(GetWorld(), pawn->PlatformID)->Possess(pawn);

		//UGameplayStatics::GetPlayerControllerFromID(GetWorld(), pawn->PlatformID)->SetInputMode(mode);
		//if(LocalControllers[i] != nullptr)
		//LocalControllers[i]->SetInputMode(mode);
	}
	//});
*/