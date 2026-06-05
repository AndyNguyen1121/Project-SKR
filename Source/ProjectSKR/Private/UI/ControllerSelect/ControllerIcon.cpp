// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/ControllerSelect/ControllerIcon.h"
#include "Components/TextBlock.h"

void UControllerIcon::NativeConstruct()
{
	Super::NativeConstruct();
}

void UControllerIcon::SetPlayerControllerIndex(int index)
{
	PlayerControllerIndex = index;
	//PlayerNumber->SetText(FText::FromString(FString::Printf(TEXT("P%i"), PlayerControllerIndex+1)));
}
