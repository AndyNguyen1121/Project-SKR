// Fill out your copyright notice in the Description page of Project Settings.


#include "DataAssets/CJ/CJCombatDataAsset.h"

UCJCombatDataAsset::UCJCombatDataAsset()
{
	bCanJump = false;
	bCanMove = false;
	bCanRotate = false;
	bIsPerformingAction = false;
	bRequireGrounded = true;
}
