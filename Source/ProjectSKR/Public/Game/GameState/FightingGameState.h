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
	None = 0,
	Local = 1,
	Training = 2,
	Online = 3
};
UENUM(BlueprintType)
enum class EGameState : uint8 {
	None = 0,
	Playing = 1,
	Menu = 2,
	PreRound = 3,
	EndRound = 4,
	WaitingForConnection = 5,
	Paused = 6,
	Super = 7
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

	float GetRoundTimePercent();

	UFUNCTION(BlueprintCallable, BlueprintPure, BlueprintGetter)
	EGameState GetCurrentGameState() { return CurrentGameState; }

	UFUNCTION(BlueprintCallable)
	void UpdateGameState(EGameState NewState);

	virtual void JoinPlayer(APlayerController* Controller);
	

	UFUNCTION(Client, Reliable)
	void ChangeCharacterInput(bool IsEnabled);
	void ChangeCharacterInput_Implementation(bool IsEnabled);

	UFUNCTION(BlueprintCallable)
	void SetGameType(EGameType gametype);

	UFUNCTION(BlueprintCallable, BlueprintPure, BlueprintGetter)
	EGameType GetGameType() { return GameType; }

	void RoundStartManager();

	UFUNCTION(Server, Reliable)
	void Server_ActivateThrowBreaks();

	UFUNCTION(NetMulticast, Reliable)
	void Multicast_ActivateThrowBreaks();

	void HandleRematch();

	void ResetRound();
private:
	
	UFUNCTION()
	void OnRep_PlayerJoined();

	UFUNCTION()
	void HandlePlayerJoined();
	
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	void Tick(float DeltaTime) override;

	void BeginDestroy() override;

	void HandleNoConUIConnection();
	
private:

	FVector LastNonZeroDirectionToEnemy;

	UPROPERTY(EditDefaultsOnly)
	float RoundStartTime = 300;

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

	class AFightingResetManager* ResetManager;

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

	UPROPERTY(EditDefaultsOnly)
	TSubclassOf<class URematchWidget> RematchWidgetClass;

	UPROPERTY(EditDefaultsOnly)
	TSubclassOf<class ARematchPawn> RematchPawn;



};
