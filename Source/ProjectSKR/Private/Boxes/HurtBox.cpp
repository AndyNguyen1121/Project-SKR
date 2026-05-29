// Fill out your copyright notice in the Description page of Project Settings.


#include "Boxes/HurtBox.h"

#include "Characters/CharacterCombatManager.h"
#include "Characters/FightingCharacter.h"
#include "Components/BoxComponent.h"
#include "GenericPlatform/GenericPlatformApplicationMisc.h"
#include "Net/UnrealNetwork.h"
#include "ProjectSKR/DebugMacros.h"


// Sets default values
AHurtBox::AHurtBox()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	DebugColor = FColor::Green;
}

void AHurtBox::InitializeBox(const FBoxInfo& BoxInfo, AFightingCharacter* FightingCharacter, int IndexInSet, int IndexInInfo, UFightingCharacterDataAsset* DataAsset)
{
	Super::InitializeBox(BoxInfo, FightingCharacter, IndexInSet, IndexInInfo, DataAsset);
	
	if (FightingCharacter->GetCombatManager()->IFrames <= 0)
	{
		BoxCollider->SetCollisionProfileName(FName("HurtBox"));
	}
	
	SetActorEnableCollision(true);
}

void AHurtBox::OnRep_HurtBoxEnabled(bool Active)
{
	if (bHurtBoxEnabled)
	{
		SoftEnable();
		Server_ChangeDebugColor(FColor::Green);
	}
	else
	{
		SoftDisable();
		Server_ChangeDebugColor(FColor::White);
	}
}

void AHurtBox::Server_SetHurtBoxEnabled_Implementation(bool Enabled)
{
	bHurtBoxEnabled = Enabled;
	OnRep_HurtBoxEnabled(!Enabled);
}

// Called when the game starts or when spawned
void AHurtBox::BeginPlay()
{
	Super::BeginPlay();
}

void AHurtBox::GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(AHurtBox, bHurtBoxEnabled)
}

void AHurtBox::DrawDebugBoxes(FColor Color)
{
	Super::DrawDebugBoxes(Color);
	
}

// Called every frame
void AHurtBox::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void AHurtBox::SoftDisable()
{
	if (BoxCollider)
		BoxCollider->SetCollisionEnabled(ECollisionEnabled::NoCollision);
}

void AHurtBox::SoftEnable()
{
	if (BoxCollider)
	BoxCollider->SetCollisionProfileName(FName("HurtBox"));
}



