// Fill out your copyright notice in the Description page of Project Settings.


#include "DataAssets/Zura/ZuraCombatDataAsset.h"

UZuraCombatDataAsset::UZuraCombatDataAsset()
{
	bCanJump = false;
	bCanMove = false;
	bCanRotate = false;
	bIsPerformingAction = false;
	bRequireGrounded = true;
	bRequireDirectionalInput = false;
}
