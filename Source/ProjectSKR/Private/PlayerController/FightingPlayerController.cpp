// Fill out your copyright notice in the Description page of Project Settings.


#include "PlayerController/FightingPlayerController.h"

#include "OnlineSubsystem.h"
#include "Cheats/FightingCheatManager.h"
#include "Interfaces/OnlineSessionDelegates.h"
#include "Interfaces/OnlineSessionInterface.h"
#include "ProjectSKR/DebugMacros.h"

AFightingPlayerController::AFightingPlayerController()
{
	bAutoManageActiveCameraTarget = false;
	CheatClass = UFightingCheatManager::StaticClass();
}

void AFightingPlayerController::OnDestroySessionComplete(FName SessionName, bool bWasSuccessful)
{
	IOnlineSubsystem* OSS = IOnlineSubsystem::Get();
	if (OSS)
	{
		IOnlineSessionPtr Sessions = OSS->GetSessionInterface();
		if (Sessions.IsValid())
		{
			// Wait for destroy to complete before traveling
			DestroySessionDelegateHandle = Sessions->AddOnDestroySessionCompleteDelegate_Handle(
				FOnDestroySessionCompleteDelegate::CreateUObject(
					this, &AFightingPlayerController::OnDestroySessionComplete
				)
			);
			Sessions->DestroySession(NAME_GameSession);
		}
	}
}

/*void AFightingPlayerController::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(AFightingPlayerController, ChosenCharacter);
}*/

void AFightingPlayerController::Client_LeaveSession_Implementation()
{
	IOnlineSubsystem* OSS = IOnlineSubsystem::Get();
	if (OSS)
	{
		IOnlineSessionPtr Sessions = OSS->GetSessionInterface();
		if (Sessions.IsValid())
		{
			Sessions->DestroySession(NAME_GameSession);
			DEBUG_ERR("DESTROYED")
		}
		
		ClientTravel("/Game/Maps/Menu", ETravelType::TRAVEL_Absolute);
	}
}
