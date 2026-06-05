// Fill out your copyright notice in the Description page of Project Settings.


#include "Game/GameState/MenusFightingGameState.h"
#include "UI/UINavigationPawn.h"
#include "UI/Menus/StartMainPawn.h"
#include "Kismet/GameplayStatics.h"
#include "UI/Menus/MainMenu.h"
#include "Game/GameInstance/FightingGameInstance.h"
//#include "GameFramework/PlayerController.h"


void AMenusFightingGameState::BeginPlay()
{
	Super::BeginPlay();
	//GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Red, FString::Printf(TEXT("Making")));
	//CreateWidget(GetWorld(), EnumWidgets[(int)CurrentMenu])->AddToViewport();
	if (instance) {
		ChangeMenuState(instance->GetMenuStatus());
	}
	else {
		CreateWidget(GetWorld(), EnumWidgets[(int)CurrentMenu])->AddToViewport();
		GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Red, FString::Printf(TEXT("Making")));
	}
	//Cast<UFightingGameInstance>
	
	//if ();
}

void AMenusFightingGameState::ChangeMenuState(EMenuSatus Status)
{
	if (CurrentMenu == Status) { return; }

	OnMenuChange.Broadcast(Status);
	
	//GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Emerald, FString::Printf(TEXT("Status %s"), *UEnum::GetValueAsString(Status)));

	if (EnumWidgets[(int)Status] == nullptr) {
		CurrentMenu = Status;
		//GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Orange, FString::Printf(TEXT("NoWidget")));
		return;
	}

	UUserWidget* widget = CreateWidget(GetWorld(), EnumWidgets[(int)Status]);


	switch (Status)
	{
	case EMenuSatus::StartScreen:
		widget->AddToViewport();
		//ClearedControllerAndRefs();
		//CreateWidget(GetWorld(), EnumWidgets[0])->AddToViewport();
		break;
	case EMenuSatus::MainMenu:
		if (CurrentMenuControllers.IsEmpty() || ! Cast<AStartMainPawn>(CurrentMenuControllers[0])) {
			
			ManageMainMenuSetup(widget);
			//FActorSpawnParameters SpawnParams;
			//SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
			//AStartMainPawn* p = GetWorld()->SpawnActor<AStartMainPawn>(MainMenuPawn.Get(), FTransform(), SpawnParams);
			//ManageMainMenuSetup(widget, p);
			//CurrentMenu = Status;
			//OnMenuChange.Broadcast(CurrentMenu);
			//return;
		}
		
		//GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Magenta, FString::Printf(TEXT("has controller %s"), *Cast<AStartMainPawn>(CurrentMenuControllers[0])->GetFName().ToString()));

		break;
	case EMenuSatus::Options:
		break;
	case EMenuSatus::ControllerSelect:
		break;
	case EMenuSatus::CharacterSelect:
		break;
	case EMenuSatus::ServerBrowser:
		break;
	default:
		break;
	}
	CurrentMenu = Status;
	if(IsValid(widget))
		widget->AddToViewport();

}

void AMenusFightingGameState::AddUIController(AUINavigationPawn* Pawn, int IndexToPlace)
{
	int index = CurrentMenuControllers.Add(Pawn);
	if (IndexToPlace != -1 && index != IndexToPlace) {
		CurrentMenuControllers.Swap(IndexToPlace, index);
	}
}


void AMenusFightingGameState::AddUIController(APlayerController* Controller, int IndexToPlace)
{
	int index = CurrentMenuControllers.Add(Cast<AUINavigationPawn>(Controller->GetPawn()));
	if (IndexToPlace != -1 && index != IndexToPlace) {
		CurrentMenuControllers.Swap(IndexToPlace, index);
	}
	//CurrentMenuControllers.Add(Cast<AUINavigationPawn>(Controller->GetPawn()));
}

void AMenusFightingGameState::ClearedControllerAndRefs()
{
	for (size_t i = CurrentMenuControllers.Num() - 1; i > 0; i--) {
		if (!CurrentMenuControllers[i]->IsDestoryed) {
			CurrentMenuControllers[i]->IsDestoryed = true;
			CurrentMenuControllers[i]->Destroy();
		}
		//CurrentMenuControllers.RemoveAt(i);
	}
	CurrentMenuControllers.Empty();
}

int AMenusFightingGameState::HasControllerClass(TSubclassOf<class AUINavigationPawn> ClassToCheck)
{
	for (size_t i = 0; i < CurrentMenuControllers.Num(); i++) {
		if (CurrentMenuControllers[i]->GetClass() == ClassToCheck.Get()) {
			return i;
		}
	}
	return -1;
}
void AMenusFightingGameState::RemoveControllerAt(int IndexToRemove)
{
	if (!CurrentMenuControllers[IndexToRemove]->IsDestoryed) {
		CurrentMenuControllers[IndexToRemove]->IsDestoryed = true;
		CurrentMenuControllers[IndexToRemove]->Destroy();
	}
	CurrentMenuControllers.RemoveAt(IndexToRemove);
}
void AMenusFightingGameState::RemoveController(APawn* PawnToRemove)
{
	AUINavigationPawn* pawn = Cast<AUINavigationPawn>(PawnToRemove);
	if (pawn == nullptr) { return; }
	
	CurrentMenuControllers.Remove(pawn);
	if (!pawn->IsDestoryed) {
		pawn->IsDestoryed = true;
		pawn->Destroy();
	}
	
}
int AMenusFightingGameState::HasControllerClass(UClass* ClassToCheck)
{
	for (size_t i = 0; i < CurrentMenuControllers.Num(); i++) {
		if (CurrentMenuControllers[i]->GetClass() == ClassToCheck) {
			return i;
		}
	}
	return -1;
}

void AMenusFightingGameState::ManageMainMenuSetup(UUserWidget* menu, AStartMainPawn* p)
{
	
	//SpawnParams.
	
	//AStartMainPawn* p = GetWorld()->SpawnActor<AStartMainPawn>(MainMenuPawn, FTransform(), SpawnParams);

	/*if (IsValid(p))
		GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Green, FString::Printf(TEXT("Not Valid From pawn")));

	else
		GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Red, FString::Printf(TEXT("Not Valid From pawn")));
	return;*/

	APlayerController* con = UGameplayStatics::CreatePlayerFromPlatformUser(GetWorld(), Cast<UFightingGameInstance>(UGameplayStatics::GetGameInstance(GetWorld()))->GetControllerPlatform(2));
	con->Possess(p);
	AddUIController(con, 0);

	//if(p)
	p->mainMenu = Cast<UMainMenu>(menu);
	p->mainMenu->SetPlayerCon(con);

	/*
	if (CurrentMenuControllers.IsEmpty()) {
		p->mainMenu->SetPlayerCon(con);
	}
	else
		p->mainMenu->SetPlayerCon(Cast<APlayerController>(CurrentMenuControllers[0]->GetController()));*/
	p->mainMenu->AddToViewport();
}

void AMenusFightingGameState::ManageMainMenuSetup(UUserWidget* menu)
{

	FActorSpawnParameters SpawnParams;
	SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

	AStartMainPawn* p = GetWorld()->SpawnActor<AStartMainPawn>(MainMenuPawn, FTransform(), SpawnParams);

	if (!p) {
		GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Red, FString::Printf(TEXT("Pawn Null")));
		return;
	}

	APlayerController* con = UGameplayStatics::GetPlayerControllerFromPlatformUser(GetWorld(), Cast<UFightingGameInstance>(UGameplayStatics::GetGameInstance(GetWorld()))->GetControllerPlatform(2));
	if (!IsValid(con)) {
		
		con = UGameplayStatics::CreatePlayerFromPlatformUser(GetWorld(), Cast<UFightingGameInstance>(UGameplayStatics::GetGameInstance(GetWorld()))->GetControllerPlatform(2));
		if (!IsValid(con)) {
			GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Red, FString::Printf(TEXT("Not Valid Controller")));
			return;
		}
	}
	con->Possess(p);
	AddUIController(con, 0);

	p->mainMenu = Cast<UMainMenu>(menu);
	p->mainMenu->SetPlayerCon(con);

}

void AMenusFightingGameState::PlaySound(USoundBase* sound) {
	UGameplayStatics::PlaySound2D(GetWorld(), sound);
}
