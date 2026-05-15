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

	TArray<FInputDeviceId> ConnectedDevices;
	int32 DeviceCount = UInputDeviceLibrary::GetAllConnectedInputDevices(ConnectedDevices);

	//UInputDeviceLibrary::GetAll
	//GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Purple, FString::Printf(TEXT("Number of Devices %i"), DeviceCount));
	/*for (int j = 0; j < DeviceCount; j++) {
		APlayerController* con = UGameplayStatics::CreatePlayer(GetWorld(), j);
	}*/
	
		
	FActorSpawnParameters Params;
	for (int i = 0; i < DeviceCount && i < 4; i++) {
	
			
			UControllerIcon* icon = CreateWidget<UControllerIcon>(GetWorld(), ControllerWidget);
			icon->IconControllerID = ConnectedDevices[i].GetId();
			icon->SetPlayerControllerIndex(i);
			Controllers.Add(icon);
			DefaultControllerBox->AddChild(icon);
			icon->Platform = FPlatformUserId::CreateFromInternalId(i);

			UGameplayStatics::CreatePlayerFromPlatformUser(GetWorld(), icon->Platform);

			AControllerSelectPawn* pawn = GetWorld()->SpawnActor<AControllerSelectPawn>(ControllerPawn, FTransform(), Params);
			pawn->ControllerToMove = Controllers[i];
			pawn->OnMoveValue.BindDynamic(this, &UControllerSelectWidget::MoveController);
			pawn->OnConfirm.BindDynamic(this, &UControllerSelectWidget::ConfirmCharacters);

			//UInputDeviceLibrary::Name

			//GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Green, FString::Printf(TEXT("Device %i"), ConnectedDevices[i].GetId()));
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
	FPlatformUserId p1 = GetPlatformFromBox(Player1Box);
	FPlatformUserId p2 = GetPlatformFromBox(Player2Box);
	UFightingGameInstance* instance = Cast<UFightingGameInstance>(UGameplayStatics::GetGameInstance(GetWorld()));

	if (p1 != -1) {
		UGameplayStatics::GetPlayerControllerFromID(GetWorld(), 0)->GetLocalPlayer()->SetPlatformUserId(p1);
		//instance->Server_SetControllerID(0, Cast<UControllerIcon>(Player1Box->GetChildAt(0))->IconControllerID());
		instance->Server_SetControllerPlatform(0, p1);
	}

	if (p2 != -1) {
		UGameplayStatics::GetPlayerControllerFromID(GetWorld(), 1)->GetLocalPlayer()->SetPlatformUserId(p2);
		//instance->Server_SetControllerID(1, p2);
		instance->Server_SetControllerPlatform(1, p2);
	}
}

FPlatformUserId UControllerSelectWidget::GetPlatformFromBox(UVerticalBox* VertBox)
{
	if (VertBox->HasAnyChildren()) {
		if (UControllerIcon* con = Cast<UControllerIcon>(VertBox->GetChildAt(0))) {
			return con->Platform;
		}
	}
	return FPlatformUserId::CreateFromInternalId(-1);
}


