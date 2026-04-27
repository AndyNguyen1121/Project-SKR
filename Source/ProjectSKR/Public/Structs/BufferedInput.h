#pragma once
#include "CoreMinimal.h"           
#include "Enums/InputTypes.h"     
#include "BufferedInput.generated.h" 

USTRUCT(BlueprintType)
struct FBufferedInput
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere)
	EInputType Input;

	UPROPERTY(EditAnywhere)
	int32 FramesElapsedSincePressed;

	UPROPERTY(EditAnywhere)
	int32 FramesHeld;

	UPROPERTY(EditAnywhere)
	bool bIsBeingHeld;
};