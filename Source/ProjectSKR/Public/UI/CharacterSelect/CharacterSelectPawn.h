// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "CharacterSelectPawn.generated.h"

DECLARE_DYNAMIC_DELEGATE_TwoParams(FOnDoneWithPlayer, bool, IsDone, class ACharacterSelectPawn*, Pawn);
UCLASS(Blueprintable)
class PROJECTSKR_API ACharacterSelectPawn : public APawn
{
	GENERATED_BODY()

public:
	// Sets default values for this pawn's properties
	ACharacterSelectPawn();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	UFUNCTION(BlueprintCallable)
	void DoneWithPlayer(bool isDone, ACharacterSelectPawn* pawn);

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	void PossessedBy(AController* NewController) override;


protected:
	UPROPERTY(BlueprintReadOnly, EditDefaultsOnly)
	class UInputMappingContext* InputMapping;

public:
	
	UPROPERTY(BlueprintReadWrite)
	class UCharacterSelectUI* UI;

	FOnDoneWithPlayer OnDoneWithPlayer;

	UPROPERTY(BlueprintReadWrite)
	int Number;
};
