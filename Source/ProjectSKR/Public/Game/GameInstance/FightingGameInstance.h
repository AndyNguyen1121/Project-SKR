// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AdvancedFriendsGameInstance.h"
#include "Engine/GameInstance.h"
#include "UI/CharacterSelect/CharacterChromaSelect.h"
#include "FightingGameInstance.generated.h"

class AFightingCharacter;
enum class EGameState : uint8;
enum class EGameType : uint8;
enum class EMenuSatus : uint8;

//struct FCharacterChromaData;

UCLASS()
class PROJECTSKR_API UFightingGameInstance : public UAdvancedFriendsGameInstance
{
	GENERATED_BODY()
	
protected:
	virtual void Init() override;
	
	void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	void Server_SetPlayerCharacterByIndex_Implementation(int PlayerIndex, TSubclassOf<class AFightingCharacter> PawnClass);

public:
	
	UFUNCTION(Server, Reliable)
	void Server_SetPlayer1Character(AFightingCharacter* Pawn);

	UFUNCTION(Server, Reliable)
	void Server_SetPlayer2Character(AFightingCharacter* Pawn);

	UFUNCTION(Server, Reliable)
	void Server_SetPlayerCharacterByIndex(int PlayerIndex, TSubclassOf<class AFightingCharacter> PawnClass);

	UFUNCTION(Server, Reliable)
	void Server_SetPlayerChromaByIndex(int PlayerIndex, FCharacterChromaData ChromaData);

	UFUNCTION()
	void PlaySoundFromInstance(class USoundBase* sound);

	FCharacterChromaData GetChromaData(int PlayerIndex);

	UFUNCTION()
	TSubclassOf<class AFightingCharacter> GetPlayer1PawnClass();

	UFUNCTION()
	TSubclassOf<class AFightingCharacter> GetPlayer2PawnClass();

	UFUNCTION()
	TSubclassOf<class AFightingCharacter> GetPlayerPawn(int Index);

	UFUNCTION(BlueprintCallable, BlueprintPure)
	EMenuSatus GetMenuStatus() { return MenuStatus; }
	UFUNCTION(BlueprintCallable)
	void SetMenuStatus(EMenuSatus newStatus); 

	UFUNCTION(BlueprintCallable, BlueprintPure)
	int GetControllerID(int PlayerIndex);

	UFUNCTION(Server, Reliable)
	void Server_SetControllerID(int PlayerIndex, int ControllerID);


	UFUNCTION(BlueprintCallable, BlueprintPure)
	FPlatformUserId GetControllerPlatform(int PlayerIndex);

	UFUNCTION(Server, Reliable)
	void Server_SetControllerPlatform(int PlayerIndex,  FPlatformUserId Platform);

protected:
	UPROPERTY(Replicated, EditAnywhere, BlueprintReadWrite)
	TSubclassOf<class AFightingCharacter> Player1Character;

	UPROPERTY(Replicated, EditAnywhere, BlueprintReadWrite)
	TSubclassOf<class AFightingCharacter> Player2Character;

	UPROPERTY(Replicated, BlueprintReadWrite)
	int Player1ControllerID = -1;

	UPROPERTY(Replicated, BlueprintReadWrite)
	int Player2ControllerID = -1;

	UPROPERTY(Replicated, BlueprintReadWrite)
	FPlatformUserId Player1Platform;

	UPROPERTY(Replicated, BlueprintReadWrite)
	FPlatformUserId Player2Platform;

	UPROPERTY(Replicated, EditAnywhere, BlueprintReadWrite)
	FCharacterChromaData Player1ChromaData;

	UPROPERTY(Replicated, EditAnywhere, BlueprintReadWrite)
	FCharacterChromaData Player2ChromaData;

	UPROPERTY(EditDefaultsOnly)
	EMenuSatus MenuStatus = (EMenuSatus)(1);
public:
	EGameState SavedGameState;
	EGameType SavedGameType;
	
	
	
};
