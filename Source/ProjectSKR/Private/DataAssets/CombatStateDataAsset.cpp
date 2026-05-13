// Fill out your copyright notice in the Description page of Project Settings.


#include "DataAssets/CombatStateDataAsset.h"

#include "StateMachine/Character/CharacterCombatStateTemplate.h"

UCombatStateDataAsset::UCombatStateDataAsset()
{
	StateClass = UCharacterCombatStateTemplate::StaticClass();
}
