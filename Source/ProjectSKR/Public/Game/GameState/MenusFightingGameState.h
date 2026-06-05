// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Game/GameState/FightingGameState.h"
#include "MenusFightingGameState.generated.h"

/**
 * 
 */
UENUM(Blueprintable)
enum class EMenuSatus : uint8 {
	None = 0,
	StartScreen = 1,
	MainMenu = 2,
	Options = 3,
	ControllerSelect = 4,
	CharacterSelect = 5,
	ServerBrowser = 6
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnMenuChange, EMenuSatus, NewStatus);
UCLASS()
class PROJECTSKR_API AMenusFightingGameState : public AFightingGameState
{
	GENERATED_BODY()
	
protected:
	void BeginPlay() override;

public:
	UFUNCTION(BlueprintCallable)
	void ChangeMenuState(EMenuSatus Status);

	UFUNCTION(BlueprintCallable, BlueprintPure, BlueprintGetter)
	EMenuSatus GetCurrentStatus() { return CurrentMenu; }

	UFUNCTION()
	void AddUIController(class AUINavigationPawn* Pawn, int IndexToPlace = -1);

	void AddUIController(APlayerController* Controller, int IndexToPlace = -1);

	int HasControllerClass(TSubclassOf<class AUINavigationPawn> ClassToCheck);

	void RemoveControllerAt(int IndexToRemove = 0);
	void RemoveController(APawn* PawnToRemove);

	UFUNCTION(BlueprintCallable)
	void PlaySound(USoundBase* sound);
private:
	void ClearedControllerAndRefs();

	int HasControllerClass(UClass* ClassToCheck);

	void ManageMainMenuSetup(UUserWidget* menu, class AStartMainPawn* p);
	void ManageMainMenuSetup(UUserWidget* menu);

protected:
	UPROPERTY(EditDefaultsOnly, BlueprintGetter = GetCurrentStatus)
	EMenuSatus CurrentMenu;

	UPROPERTY(EditDefaultsOnly)
	TSubclassOf<class UStartMenu> StartMenu;

	TArray<class AUINavigationPawn*> CurrentMenuControllers;

	UPROPERTY(EditDefaultsOnly)
	TArray<TSubclassOf<UUserWidget>> EnumWidgets;

	UPROPERTY(EditDefaultsOnly)
	TSubclassOf<class AStartMainPawn> MainMenuPawn;

public:
	UPROPERTY(BlueprintCallable, BlueprintAssignable)
	FOnMenuChange OnMenuChange;

public:
	/*template<typename T>
	FORCEINLINE bool ArePawnsEqual(T ClassToCheck) {
		return Cast<T>(CurrentMenuController) != nullptr;
	}*/
};


