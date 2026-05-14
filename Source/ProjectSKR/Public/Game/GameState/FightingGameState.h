// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameStateBase.h"
#include "FightingGameState.generated.h"

class AFightingCharacter;
class AFightingGameMode;

/**
 * 
 */
UENUM(BlueprintType)
enum class EGameType : uint8 {
	Local = 0,
	Training = 1,
	Online = 2,
};
UENUM(BlueprintType)
enum class EGameState : uint8 {
	Playing = 0,
	Menu = 1,
	PreRound = 2,
	WaitingForConnection = 3,
	Paused = 4,
	Super = 5
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnGameStateChange, EGameState, NewGameState);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnPlayerJoin);
UCLASS()
class PROJECTSKR_API AFightingGameState : public AGameStateBase
{
	GENERATED_BODY()
	friend class AFightingGameMode;

public:
	AFightingGameState();

	void BeginPlay() override;

	UFUNCTION()
	AFightingCharacter* GetPlayerOne();

	UFUNCTION()
	AFightingCharacter* GetPlayerTwo();
	
	AFightingCharacter* GetEnemyPlayer(const APawn* Player);

	FVector GetDirectionToEnemy(const AFightingCharacter* Player);

	UFUNCTION(BlueprintCallable, BlueprintGetter)
	float GetRoundTime() { return ElapsedTime; }

	UFUNCTION(BlueprintCallable, BlueprintPure, BlueprintGetter)
	EGameState GetCurrentGameState() { return CurrentGameState; }

	UFUNCTION(BlueprintCallable)
	void UpdateGameState(EGameState NewState);

	virtual void JoinPlayer(APlayerController* Controller);
	

	UFUNCTION(Client, Reliable)
	void ChangeCharacterInput(bool IsEnabled);
	void ChangeCharacterInput_Implementation(bool IsEnabled);

	virtual void JoinPlayer(APlayerController* Controller);
	
	UFUNCTION(BlueprintCallable)
	void SetGameType(EGameType gametype);

	UFUNCTION(Server, Reliable)
	void Server_ActivateThrowBreaks();

	UFUNCTION(NetMulticast, Reliable)
	void Multicast_ActivateThrowBreaks();

	UFUNCTION(Client, Reliable)
	void ChangeCharacterInput(bool IsEnabled);
	void ChangeCharacterInput_Implementation(bool IsEnabled);

	UFUNCTION(Server, Reliable)
	void Server_ActivateThrowBreaks();

	UFUNCTION(NetMulticast, Reliable)
	void Multicast_ActivateThrowBreaks();

private:
	
	UFUNCTION()
	void OnRep_PlayerJoined();

	UFUNCTION()
	void HandlePlayerJoined();
	
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	void Tick(float DeltaTime) override;

	void BeginDestroy() override;
	
	class UFightingGameInstance* instance;

private:

	FVector LastNonZeroDirectionToEnemy;

	UPROPERTY(EditDefaultsOnly)
	float RoundStartTime = 99;

	UPROPERTY(Replicated, BlueprintGetter = GetRoundTime)
	float ElapsedTime = 0;

	UPROPERTY(Replicated, VisibleAnywhere)
	bool IsRunning = false;

	UPROPERTY(Replicated, BlueprintGetter = GetCurrentGameState)
	EGameState CurrentGameState = EGameState::Playing;

	UPROPERTY(ReplicatedUsing=OnRep_PlayerJoined)
	APlayerController* PlayerControllerOne;
	UPROPERTY(ReplicatedUsing=OnRep_PlayerJoined)
	APlayerController* PlayerControllerTwo;

	UPROPERTY(EditAnywhere, meta=(AllowPrivateAccess))
	float ThrowBreakCooldown;

	UPROPERTY(Replicated)
	bool bCanThrowBreak;

public:
	UPROPERTY(Replicated, BlueprintAssignable)
	FOnGameStateChange OnGameStateChange;

	UPROPERTY(Replicated, BlueprintAssignable)
	FOnPlayerJoin OnPlayerJoin;


	UPROPERTY(Replicated, BlueprintReadWrite, EditAnywhere, BlueprintGetter = GetGameType)
	EGameType GameType;

protected:
	UPROPERTY(ReplicatedUsing=OnRep_PlayerJoined, VisibleAnywhere, meta=(AllowPrivateAccess))
	AFightingCharacter* Player1;

	UPROPERTY(ReplicatedUsing=OnRep_PlayerJoined, VisibleAnywhere, meta=(AllowPrivateAccess))
	AFightingCharacter* Player2;

	class UFightingGameInstance* instance;

};
