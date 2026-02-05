#pragma once
#include "CoreMinimal.h"           
#include "Enums/InputTypes.h"     
#include "BufferedInput.generated.h" 

USTRUCT(BlueprintType)
struct FBufferedInput
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	EInputType Input;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 FramesElapsed;
};