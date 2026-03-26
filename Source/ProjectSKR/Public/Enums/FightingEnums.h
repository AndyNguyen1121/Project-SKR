#pragma once

#include "CoreMinimal.h"
#include "FightingEnums.generated.h"

UENUM(BlueprintType)
enum class EBoxType : uint8
{
	EBT_Hit UMETA(DisplayName = "HitBox"),
	EBT_Hurt UMETA(DisplayName = "HurtBox"),
	EBT_Block UMETA(DisplayName = "BlockBox"),
};
UENUM(BlueprintType)
enum class EHitBoxType : uint8
{
	EHBT_High UMETA(DisplayName = "High"),
	EHBT_Low UMETA(DisplayName = "Low"),
	EHBT_OverHead UMETA(DisplayName = "Overhead")
};

UENUM(BlueprintType)
enum class EBlockBoxType : uint8
{
	EBBT_None UMETA(DisplayName = "None"),
	EBBT_High UMETA(DisplayName = "High"),
	EBBT_Low UMETA(DisplayName = "Low"),
};

UENUM(BlueprintType)
enum class EGrabBoxType : uint8
{
	EGBT_Grab UMETA(DisplayName = "Grab"),
	EGBT_HitGrab UMETA(DisplayName = "HitGrab"),
	EGBT_CmdGrab UMETA(DisplayName = "CmdGrab")
};

UENUM(BlueprintType)
enum class EBlockState : uint8
{
	EBS_None UMETA(DisplayName = "None"),
	EBS_High UMETA(DisplayName = "High"),
	EBS_Low UMETA(DisplayName = "Low")
};