// Fill out your copyright notice in the Description page of Project Settings.


#include "Boxes/HitBox.h"

#include "Components/BoxComponent.h"
#include "Net/UnrealNetwork.h"
#include "ProjectSKR/DebugMacros.h"


// Sets default values
AHitBox::AHitBox()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	DebugColor = FColor::Green;
}


// Called every frame
void AHitBox::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void AHitBox::InitializeBox(const FBoxInfo& BoxInfo, AFightingCharacter* FightingCharacter, int IndexInInfo, UFightingCharacterDataAsset* DataAsset)
{
	Super::InitializeBox(BoxInfo, FightingCharacter, IndexInInfo, DataAsset);
	this->Damage = BoxInfo.Damage;
	this->HitBoxType = BoxInfo.HitBoxType;
	BoxCollider->SetCollisionProfileName(FName("HitBox"));
	DEBUG_LOG("ads")
}



void AHitBox::EnableHitBoxDamage()
{
	bHitBoxCanDamage = true;
	SetActorEnableCollision(true);
	if (!HasAuthority())
	{
		Server_ChangeDebugColor(FColor::Red);
	}
}

void AHitBox::DisableHitBoxDamage()
{
	bHitBoxCanDamage = false;
	SetActorEnableCollision(false);
	if (!HasAuthority())
	{
		Server_ChangeDebugColor(FColor::Yellow);
	}
}

// Called when the game starts or when spawned
void AHitBox::BeginPlay()
{
	Super::BeginPlay();
	BoxCollider->OnComponentBeginOverlap.AddDynamic(this, &AHitBox::OnBoxOverlap);
	SetActorEnableCollision(false);
}

void AHitBox::DrawDebugBoxes(FColor Color)
{
	Super::DrawDebugBoxes(Color);
}

void AHitBox::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(AHitBox, Damage);
	DOREPLIFETIME(AHitBox, HitBoxType)
}

void AHitBox::OnBoxOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp,
	int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (GetInstigator() && !GetInstigator()->IsLocallyControlled())
		return;

	if (GetInstigator() == OtherActor->GetInstigator())
	{
		return;
	}

	DEBUG_LOG(OtherActor->GetName());
}


void AHitBox::Server_ChangeDebugColor_Implementation(const FColor& Color)
{
	DebugColor = Color;
}

