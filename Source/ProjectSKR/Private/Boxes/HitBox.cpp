// Fill out your copyright notice in the Description page of Project Settings.


#include "Boxes/HitBox.h"

#include "Characters/CharacterBoxManager.h"
#include "Characters/FightingCharacter.h"
#include "Components/BoxComponent.h"
#include "DamageTypes/LightDamage.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetSystemLibrary.h"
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
	if ((GetInstigator() && !GetInstigator()->IsLocallyControlled())
		|| (GetInstigator() == OtherActor->GetInstigator())
		|| !IsValid(FightingCharacterOwner)
		|| FightingCharacterOwner->bHitOpponent)
		return;

	FightingCharacterOwner->bHitOpponent = true;
	BoxCollider->SetWorldRotation(FightingCharacterOwner->GetActorForwardVector().Rotation());

	TArray<AActor*> ActorsToIgnore;
	ActorsToIgnore.Append(FightingCharacterOwner->GetBoxManager()->RetrieveBoxActors(EBoxType::EBT_Hit));
	ActorsToIgnore.Append(FightingCharacterOwner->GetBoxManager()->RetrieveBoxActors(EBoxType::EBT_Hurt));
	ActorsToIgnore.Append(FightingCharacterOwner->GetBoxManager()->RetrieveBoxActors(EBoxType::EBT_Block));
	FHitResult Hit;
	
	if (UKismetSystemLibrary::LineTraceSingle(
		this,
		GetActorLocation(),
		OtherActor->GetActorLocation(),
		TraceTypeQuery1,
		false,
		ActorsToIgnore,
		EDrawDebugTrace::ForDuration,
		Hit,
		true))
	{
		DEBUG_ERR(Hit.GetActor()->GetName())
	}

	Server_ApplyPointDamage(OtherActor);
	DEBUG_LOG(OtherActor->GetOwner()->GetName());
}

void AHitBox::Server_ApplyPointDamage_Implementation(AActor* OtherActor)
{
	FVector HitDirection = OtherActor->GetActorLocation() - GetActorLocation();
	HitDirection.Z = 0;
	HitDirection.Normalize();
	
	FHitResult Hit;
	UGameplayStatics::ApplyPointDamage(
		OtherActor->GetOwner(),
		10,
		HitDirection,
		Hit,
		GetOwner()->GetInstigatorController(),
		GetOwner(),
		ULightDamage::StaticClass());
}


void AHitBox::Server_ChangeDebugColor_Implementation(const FColor& Color)
{
	DebugColor = Color;
}

