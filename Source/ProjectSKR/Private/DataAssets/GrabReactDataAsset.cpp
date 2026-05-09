// Fill out your copyright notice in the Description page of Project Settings.


#include "DataAssets/GrabReactDataAsset.h"

#include "StateMachine/Character/CustomScripts/GrabReactCombatState.h"

UGrabReactDataAsset::UGrabReactDataAsset()
{
	StateClass = UGrabReactCombatState::StaticClass();
}
