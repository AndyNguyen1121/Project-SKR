#pragma once


#include "CoreMinimal.h"
#include "Enums/CharacterNames.h"
#include "CharacterGrabReaction.generated.h"

class UGrabReactDataAsset;
enum class ECharacterName : uint8;

USTRUCT(BlueprintType)
struct FCharacterGrabReaction
{
	GENERATED_BODY()
	
	UPROPERTY(EditAnywhere)
	ECharacterName CharacterID;

	UPROPERTY(EditAnywhere)
	UGrabReactDataAsset* GrabReactDataAsset;
};
