// Fill out your copyright notice in the Description page of Project Settings.


#include "DataAssets/CombatDefaultDataAsset.h"

void UCombatDefaultDataAsset::SyncReactions()
{
	for (EReactionState State : TEnumRange<EReactionState>())
	{
		ReactionStates.FindOrAdd(State, nullptr);
	}
}

void UCombatDefaultDataAsset::PostLoad()
{
	Super::PostLoad();
	SyncReactions();
}

#if WITH_EDITOR
void UCombatDefaultDataAsset::PostEditChangeProperty(FPropertyChangedEvent& PropertyChangedEvent)
{
	Super::PostEditChangeProperty(PropertyChangedEvent);
	SyncReactions();
	Modify(); 
}
#endif
