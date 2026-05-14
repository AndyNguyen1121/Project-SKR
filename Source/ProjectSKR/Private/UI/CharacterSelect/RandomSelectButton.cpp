// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/CharacterSelect/RandomSelectButton.h"
#include "Math/UnrealMathUtility.h"

TSubclassOf<class AFightingCharacter> URandomSelectButton::GetCharacter()
{

	return CharacterList[FMath::RandRange(0, CharacterList.Num()-1)];
}
