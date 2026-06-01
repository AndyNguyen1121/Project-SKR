// Fill out your copyright notice in the Description page of Project Settings.


#include "Boxes/HitBox.h"

#include "Characters/CharacterBoxManager.h"
#include "Characters/CharacterCombatManager.h"
#include "Characters/CharacterEffectsManager.h"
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

	if (IsValid(FightingCharacterOwner) && FightingCharacterOwner->IsLocallyControlled())
	{
		AttackVelocity = (GetActorLocation() - PreviousPosition) / DeltaTime;
		PreviousPosition = GetActorLocation();
	}
}

void AHitBox::InitializeBox(const FBoxInfo& BoxInfo, AFightingCharacter* FightingCharacter, int IndexInSet, int IndexInInfo, UFightingCharacterDataAsset* DataAsset)
{
	Super::InitializeBox(BoxInfo, FightingCharacter, IndexInSet, IndexInInfo, DataAsset);
	this->Damage = BoxInfo.AttackAttributes.Damage;
	this->HitBoxType = BoxInfo.AttackAttributes.HitBoxType;
	BoxCollider->SetCollisionProfileName(FName("NoCollision"));
}

void AHitBox::EnableHitBoxDamage()
{
	bHitBoxCanDamage = true;
	BoxCollider->SetCollisionProfileName(FName("HitBox"));
	PreviousPosition = GetActorLocation();
	if (!HasAuthority())
	{
		Server_ChangeDebugColor(FColor::Red);
	}
}

void AHitBox::DisableHitBoxDamage()
{
	bHitBoxCanDamage = false;
	BoxCollider->SetCollisionProfileName(FName("NoCollision"));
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
	if ((GetInstigator() == OtherActor->GetInstigator())
		|| !IsValid(FightingCharacterOwner)
		|| FightingCharacterOwner->GetCombatManager()->bHitOpponent
		|| !FightingCharacterOwner->IsLocallyControlled()
		|| !CurrentDataAsset)
		return;

	if (AFightingCharacter* EnemyCharacter = Cast<AFightingCharacter>(OtherActor->GetOwner()))
	{
		if (EnemyCharacter->CanDamageCharacter(CurrentBoxInfo.AttackAttributes))
		{
			FightingCharacterOwner->GetCombatManager()->RegisterSuccessfulHit(CurrentBoxInfo.AttackAttributes.HitBoxType); // register successful hit
		}
		else
		{
			return;
		}
	}
	else
	{
		return;
	}
	
	BoxCollider->SetWorldRotation(FightingCharacterOwner->GetActorForwardVector().Rotation());

	TArray<AActor*> ActorsToIgnore;
	ActorsToIgnore.Append(FightingCharacterOwner->GetBoxManager()->RetrieveBoxActors(EBoxType::EBT_Hit));
	ActorsToIgnore.Append(FightingCharacterOwner->GetBoxManager()->RetrieveBoxActors(EBoxType::EBT_Hurt));
	ActorsToIgnore.Append(FightingCharacterOwner->GetBoxManager()->RetrieveBoxActors(EBoxType::EBT_Block));
	FHitResult Hit;

	if (UKismetSystemLibrary::LineTraceSingle(
		this,
		GetActorLocation(),
		OtherActor->GetOwner()->GetActorLocation(),
		TraceTypeQuery1,
		false,
		ActorsToIgnore,
		EDrawDebugTrace::None,
		Hit,
		true))
	{
		FightingCharacterOwner->GetEffectsManager()->Server_PlayHitEffect(Hit.ImpactPoint, (-AttackVelocity).Rotation());
	}

	Server_DealDamage(OtherActor, CurrentDataAsset, CurrentBoxInfo.AttackAttributes, FightingCharacterOwner->GetActorForwardVector());

	if (IsValid(FightingCharacterOwner->GetCombatManager()) && CurrentDataAsset)
		FightingCharacterOwner->GetCombatManager()->SetHitstopDuration(CurrentDataAsset->HitstopFrames);
}

void AHitBox::Server_DealDamage_Implementation(AActor* OtherActor, UFightingCharacterDataAsset* DataAsset, FAttackAttributes AttackAttributes, FVector HitBoxVelocity)
{
	if (AFightingCharacter* EnemyCharacter = Cast<AFightingCharacter>(OtherActor->GetOwner()))
	{
		EnemyCharacter->GetCombatManager()->ProcessAttackAttributes(AttackAttributes, GetOwner(), DataAsset->HitstopFrames, HitBoxVelocity);
	}
}

