// Fill out your copyright notice in the Description page of Project Settings.


//#include "UI/ControllerSelect/ControllerSelectWidget.h"
#include "UI/ControllerSelect/ControllerSelectWidget.h"
#include "Components/VerticalBox.h"
#include "Kismet/GameplayStatics.h"
#include "UI/ControllerSelect/ControllerIcon.h"
#include "UI/ControllerSelect/ControllerSelectPawn.h"
#include "Game/GameInstance/FightingGameInstance.h"
#include "GameFramework/InputDeviceLibrary.h"
#include "TimerManager.h"
#include <Blueprint/WidgetLayoutLibrary.h>



void UControllerSelectWidget::NativeConstruct()
{
	Super::NativeConstruct();

	instance = Cast<UFightingGameInstance>(UGameplayStatics::GetGameInstance(GetWorld()));
	GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Purple, FString::Printf(TEXT("Controller Widget")));
	//instance->Server_SetControllerPlatform(0, FPlatformUserId::CreateFromInternalId(-1));

	//instance->Server_SetControllerPlatform(1, FPlatformUserId::CreateFromInternalId(-1));

	TArray<FPlatformUserId> ConnectedDevices;
	int32 DeviceCount = UInputDeviceLibrary::GetAllActiveUsers(ConnectedDevices);
	
	
	//UInputDeviceLibrary::GetAll
	//GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Purple, FString::Printf(TEXT("Number of Devices %i"), DeviceCount));
	/*for (int j = 0; j < DeviceCount; j++) {
		APlayerController* con = UGameplayStatics::CreatePlayer(GetWorld(), j);
	}*/
	
		
	FActorSpawnParameters Params;

	FInputModeGameAndUI mode;
	mode.ShouldFlushInputOnViewportFocus();

	for (int i = 0; i < DeviceCount && i < 4; i++) {
	
			
		UControllerIcon* icon = CreateWidget<UControllerIcon>(GetWorld(), ControllerWidget);
		//icon->IconControllerID = ConnectedDevices[i].GetId();
		icon->SetPlayerControllerIndex(i);
		Controllers.Add(icon);
		DefaultControllerBox->AddChild(icon);
		icon->Platform = ConnectedDevices[i];
		//icon->Platform = CreatePlayerID(i);
			//icon->Platform = FPlatformUserId::CreateFromInternalId(i);
		UGameplayStatics::CreatePlayerFromPlatformUser(GetWorld(), icon->Platform);

		AControllerSelectPawn* pawn = GetWorld()->SpawnActor<AControllerSelectPawn>(ControllerPawn, FTransform(), Params);
		pawn->ControllerToMove = Controllers[i];
		pawn->OnMoveValue.BindDynamic(this, &UControllerSelectWidget::MoveController);
		pawn->OnConfirm.BindDynamic(this, &UControllerSelectWidget::ConfirmCharacters);

		UGameplayStatics::GetPlayerController(GetWorld(), i)->Possess(pawn);
		UGameplayStatics::GetPlayerController(GetWorld(), i)->SetInputMode(mode);
			//GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Yellow, FString::Printf(TEXT("Player %i platform %i"), i, icon->Platform.GetInternalId()));
		
		//GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Purple, FString::Printf(TEXT("Number of Devices %i"), DeviceCount));
	}
	//SetFocus();


	
}

void UControllerSelectWidget::MoveController(int MoveChange, UControllerIcon* IconToMove)
{
	
	IconToMove->CurrentPosition = FMath::Clamp(IconToMove->CurrentPosition + MoveChange, 0, 2);

	switch (IconToMove->CurrentPosition)
	{
	case 0:
		
		if (!Player1Box->HasAnyChildren()) {
			IconToMove->RemoveFromParent();
			Player1Box->AddChild(IconToMove);
			
		}
		break;
	case 1:
		IconToMove->RemoveFromParent();
		DefaultControllerBox->AddChild(IconToMove);
		break;
	case 2:
		if (!Player2Box->HasAnyChildren()) {
			IconToMove->RemoveFromParent();
			Player2Box->AddChild(IconToMove);
		}
		break;
	default:
		break;
	}

	
	
}

void UControllerSelectWidget::ConfirmCharacters()
{
	RemoveFromParent();
	//UWidgetLayoutLibrary::RemoveAllWidgets(this);
	FPlatformUserId p1 = GetPlatformFromBox(Player1Box);
	FPlatformUserId p2 = GetPlatformFromBox(Player2Box);
	//UFightingGameInstance* instance = Cast<UFightingGameInstance>(UGameplayStatics::GetGameInstance(GetWorld()));

	if (p1 != -1) {
		UGameplayStatics::GetPlayerControllerFromID(GetWorld(), 0)->GetLocalPlayer()->SetPlatformUserId(p1);
		//instance->Server_SetControllerID(0, Cast<UControllerIcon>(Player1Box->GetChildAt(0))->IconControllerID());
		instance->Server_SetControllerPlatform(0, p1);
		
	}

	if (p2 != -1) {
		if(UGameplayStatics::GetNumPlayerControllers(GetWorld()) >= 2)
			UGameplayStatics::GetPlayerControllerFromID(GetWorld(), 1)->GetLocalPlayer()->SetPlatformUserId(p2);
		//instance->Server_SetControllerID(1, p2);
		instance->Server_SetControllerPlatform(1, p2);

	}

	Destruct();
	//GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Magenta, FString::Printf(TEXT("Player 1 platform %i, Player 2 platform %i"), p1.GetInternalId(), p2.GetInternalId()));
}

FPlatformUserId UControllerSelectWidget::GetPlatformFromBox(UVerticalBox* VertBox)
{
	if (VertBox->HasAnyChildren()) {
		//GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Green, FString::Printf(TEXT("Has Children %i"), VertBox->GetChildrenCount()));

		if (UControllerIcon* con = Cast<UControllerIcon>(VertBox->GetChildAt(0))) {
			return con->Platform;
		}
	}
	return FPlatformUserId::CreateFromInternalId(-1);
}

FPlatformUserId UControllerSelectWidget::CreatePlayerID(int index)
{
	if (instance->GetControllerPlatform(index) != -1) {
		PlatformIDs.Add(instance->GetControllerPlatform(index));
		//GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Orange, FString::Printf(TEXT("Player %i platform %i"), index, instance->GetControllerPlatform(index).GetInternalId()));
		return instance->GetControllerPlatform(index);
	}

	for (FPlatformUserId id : PlatformIDs) {
		if (id.GetInternalId() == index) {
			TArray<FPlatformUserId> ConnectedDevices;
			int32 DeviceCount = UInputDeviceLibrary::GetAllActiveUsers(ConnectedDevices);

			FPlatformUserId createdID = FPlatformUserId::CreateFromInternalId(FMath::WrapExclusive(index -1, 0, DeviceCount));
			PlatformIDs.Add(createdID);

			//GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Magenta, FString::Printf(TEXT("Player %i Set to %i"), index, createdID.GetInternalId()));
			return createdID;
		}

		FPlatformUserId createdID = FPlatformUserId::CreateFromInternalId(index);
		PlatformIDs.Add(createdID);
		//GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Yellow, FString::Printf(TEXT("Player %i platform %i"), index, createdID.GetInternalId()));

		return createdID;
	}

	return FPlatformUserId::CreateFromInternalId(-1);
}

	


