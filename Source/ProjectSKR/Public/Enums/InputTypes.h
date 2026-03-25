#pragma once

UENUM(BlueprintType)
enum class EInputType : uint8
{
	EIT_Light UMETA(DisplayName = "Light"),
	EIT_Heavy UMETA(DisplayName = "Heavy"),
	EIT_Special UMETA(DisplayName = "Special"),
	EIT_Block UMETA(DisplayName = "Block"),
	EIT_Dash UMETA(DisplayName = "Dash"),
	EIT_Jump UMETA(DisplayName = "Jump"),
	EIT_Sidestep UMETA(DisplayName = "Sidestep"),
	EIT_Grab UMETA(DisplayName = "Grab"),
	EIT_Up UMETA(DisplayName = "Up"),
	EIT_Down UMETA(DisplayName = "Down"),
	EIT_Right UMETA(DisplayName = "Right"),
	EIT_Left UMETA(DisplayName = "Left"),
	EIT_Forward UMETA(DisplayName = "Forward"),
	EIT_Back UMETA(DisplayName = "Back"),
	EIT_Neutral UMETA(DisplayName = "Neutral")
};
