// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/ControllerSelect/ControllerSelectWidget.h"
#include "Components/VerticalBox.h"
#include "Kismet/GameplayStatics.h"
#include "UI/ControllerSelect/ControllerIcon.h"
#include "UI/ControllerSelect/ControllerSelectPawn.h"
#include "Game/GameInstance/FightingGameInstance.h"
#include "GameFramework/InputDeviceLibrary.h"
#include "TimerManager.h"



void UControllerSelectWidget::NativeConstruct()
{
	Super::NativeConstruct();
	FTimerHandle handle;
	FTimerManagerTimerParameters manager;

	TArray<FInputDeviceId> ConnectedDevices;
	int32 DeviceCount = UInputDeviceLibrary::GetAllConnectedInputDevices(ConnectedDevices);

	//GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Purple, FString::Printf(TEXT("Number of Devices %i"), DeviceCount));
	/*for (int j = 0; j < DeviceCount; j++) {
		APlayerController* con = UGameplayStatics::CreatePlayer(GetWorld(), j);
	}*/
	
		
	FActorSpawnParameters Params;
	for (int i = 0; i < DeviceCount && i < 4; i++) {
	
			UGameplayStatics::CreatePlayer(GetWorld(), i);
			UControllerIcon* icon = CreateWidget<UControllerIcon>(GetWorld(), ControllerWidget);
			icon->IconControllerID = ConnectedDevices[i].GetId();
			icon->SetPlayerControllerIndex(i);
			Controllers.Add(icon);
			DefaultControllerBox->AddChild(icon);

			AControllerSelectPawn* pawn = GetWorld()->SpawnActor<AControllerSelectPawn>(ControllerPawn, FTransform(), Params);
			pawn->ControllerToMove = Controllers[i];
			pawn->OnMoveValue.BindDynamic(this, &UControllerSelectWidget::MoveController);
			pawn->OnConfirm.BindDynamic(this, &UControllerSelectWidget::ConfirmCharacters);

			//UInputDeviceLibrary::Name

			GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Green, FString::Printf(TEXT("Device %i"), ConnectedDevices[i].GetId()));
			/*
			if (IsValid(UGameplayStatics::GetPlayerController(GetWorld(), i))) {
				GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Green, FString::Printf(TEXT("Valid Controller")));
			}
			else {
				GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Red, FString::Printf(TEXT("NOT Valid Controller")));
			}

			if (IsValid(pawn)) {
				GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Green, FString::Printf(TEXT("Valid Pawn")));
			}
			else {
				GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Red, FString::Printf(TEXT("NOT Valid Pawn")));
			}*/

			//con->Possess(pawn);
			UGameplayStatics::GetPlayerController(GetWorld(), i)->Possess(pawn);
		
		//GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Purple, FString::Printf(TEXT("Number of Devices %i"), DeviceCount));
	}
	//if (DeviceCount < 1) {
		//UGameplayStatics::CreatePlayer(GetWorld(), -1);
	//}
	
}

void UControllerSelectWidget::MoveController(int MoveChange, UControllerIcon* IconToMove)
{
	IconToMove->CurrentPosition = FMath::Clamp(IconToMove->CurrentPosition + MoveChange, 0, 2);

	switch (IconToMove->CurrentPosition)
	{
	case 0:
		IconToMove->RemoveFromParent();
		if(!Player1Box->HasAnyChildren())
			Player1Box->AddChild(IconToMove);
		break;
	case 1:
		IconToMove->RemoveFromParent();
		DefaultControllerBox->AddChild(IconToMove);
		break;
	case 2:
		IconToMove->RemoveFromParent();
		if (!Player2Box->HasAnyChildren())
			Player2Box->AddChild(IconToMove);
		break;
	default:
		break;
	}
}

void UControllerSelectWidget::ConfirmCharacters()
{
	int p1 = GetControllerIDFromBox(Player1Box);
	int p2 = GetControllerIDFromBox(Player2Box);
	UFightingGameInstance* instance = Cast<UFightingGameInstance>(UGameplayStatics::GetGameInstance(GetWorld()));

	if (p1 != -1) {
		UGameplayStatics::GetPlayerControllerFromID(GetWorld(), 0)->GetLocalPlayer()->SetControllerId(p1);
		instance->Server_SetControllerID(0, p1);
	}

	if (p2 != -1) {
		UGameplayStatics::GetPlayerControllerFromID(GetWorld(), 1)->GetLocalPlayer()->SetControllerId(p2);
		instance->Server_SetControllerID(1, p2);
	}
}

int UControllerSelectWidget::GetControllerIDFromBox(UVerticalBox* VertBox)
{
	if (VertBox->HasAnyChildren()) {
		if (UControllerIcon* con = Cast<UControllerIcon>(VertBox->GetChildAt(0))) {
			return con->IconControllerID;
		}
	}
	return -1;
}


