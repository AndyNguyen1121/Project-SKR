#pragma once

#include "CoreMinimal.h"
#include "FightingEnums.generated.h"

UENUM(BlueprintType)
enum class EBoxType : uint8
{
	EBT_Hit UMETA(DisplayName = "HitBox"),
	EBT_Hurt UMETA(DisplayName = "HurtBox"),
	EBT_Block UMETA(DisplayName = "BlockBox"),
	EBT_Grab UMETA(DisplayName = "GrabBox")
};
UENUM(BlueprintType)
enum class EHitBoxType : uint8
{
	EHBT_High UMETA(DisplayName = "High"),
	EHBT_Low UMETA(DisplayName = "Low")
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

UENUM(BlueprintType, meta=(Bitflags, UseEnumValuesAsMaskValuesInEditor = "true"))
enum class ESpecialAttributes : uint8
{
	ESA_None = 0 UMETA(Hidden),
	ESA_Special = 1 << 0 UMETA(DisplayName = "Special"), 
	ESA_OTG = 1 << 1 UMETA(DisplayName = "OTG"), 
	ESA_Sweep = 1 << 2 UMETA(DisplayName = "Sweep"),  
	ESA_Launcher = 1 << 3 UMETA(DisplayName = "Launcher"),
	ESA_Overhead = 1 << 4 UMETA(DisplayName = "Overhead"), 
};
ENUM_CLASS_FLAGS(ESpecialAttributes);

UENUM(BlueprintType)
enum class EReactionState : uint8
{
	
	ERS_StunL UMETA(DisplayName = "StunL"),
	ERS_StunH UMETA(DisplayName = "StunH"),
	ERS_StunOH UMETA(DisplayName = "StunOH"),
	ERS_AirStunL UMETA(DisplayName = "AirStunL"),
	ERS_AirStunH UMETA(DisplayName = "AirStunH"),
	ERS_KnockDown UMETA(DisplayName = "KnockDown"),
	ERS_KnockDownReco UMETA(DisplayName = "KnockDownReco"),
	ERS_StunLaunch UMETA(DisplayName = "StunLaunch"),
	ERS_BlockFlinchCrouch UMETA(DisplayName = "BlockFlinchCrouch"),
	ERS_BlockFlinchStanding UMETA(DisplayName = "BlockFlinchStanding"),

	Count UMETA(Hidden),
	ERS_None UMETA(Hidden),
};
ENUM_RANGE_BY_COUNT(EReactionState, EReactionState::Count)