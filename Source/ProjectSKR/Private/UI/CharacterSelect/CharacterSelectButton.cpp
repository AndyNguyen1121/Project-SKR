// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/CharacterSelect/CharacterSelectButton.h"

TSubclassOf<class AFightingCharacter> UCharacterSelectButton::GetCharacterColor2()
{
    if (!IsValid(ButtonCharacterColor2)) {
        return ButtonCharacter;
    }
    return ButtonCharacterColor2;
}
