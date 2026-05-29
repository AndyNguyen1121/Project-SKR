// Fill out your copyright notice in the Description page of Project Settings.


#include "Projectiles/Projectile.h"

#include "Characters/CharacterCombatManager.h"
#include "Characters/CharacterEffectsManager.h"
#include "Characters/FightingCharacter.h"
#include "Components/BoxComponent.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "Net/UnrealNetwork.h"
#include "ProjectSKR/DebugMacros.h"


// Sets default values
AProjectile::AProjectile()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	HitCollider = CreateDefaultSubobject<UBoxComponent>(TEXT("HitBox"));
	SetRootComponent(HitCollider);
	HitCollider->SetCollisionProfileName(FName("HitBox"));
	
}

// Called when the game starts or when spawned
void AProjectile::BeginPlay()
{
	Super::BeginPlay();

	MoveDirection.Normalize();
	HitCollider->OnComponentBeginOverlap.AddDynamic(this, &AProjectile::OnBoxOverlap);

	LocalMoveDirection = GetActorForwardVector() * MoveDirection.X;
	LocalMoveDirection += GetActorRightVector() * MoveDirection.Y;
	LocalMoveDirection += GetActorUpVector() * MoveDirection.Z;
}

void AProjectile::FixedUpdate()
{
	
	AddActorWorldOffset(LocalMoveDirection * Speed * GetWorld()->GetDeltaSeconds());
}

void AProjectile::GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(AProjectile, bHitEnemy);
}

// Called every frame
void AProjectile::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	while (FixedUpdateAccumulator >= FixedUpdateInterval)
	{
		FixedUpdate();
		FixedUpdateAccumulator -= FixedUpdateInterval;
	}
	FixedUpdateAccumulator += DeltaTime;
}

void AProjectile::OnBoxOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if ((GetInstigator() == OtherActor->GetInstigator())
		|| !IsValid(FightingCharacterOwner)
		|| !FightingCharacterOwner->IsLocallyControlled()
		|| bHitEnemy)
		return;

	if (AFightingCharacter* EnemyCharacter = Cast<AFightingCharacter>(OtherActor->GetOwner()))
	{
		if (EnemyCharacter->CanDamageCharacter(AttackAttributes))
		{
			HitCollider->SetCollisionEnabled(ECollisionEnabled::NoCollision);
			SetActorHiddenInGame(true);
			Server_DealDamage(OtherActor, AttackAttributes, LocalMoveDirection);	
			
		}
		else
		{
			return;
		}
	}
}

void AProjectile::Server_DealDamage_Implementation(AActor* OtherActor,
	FAttackAttributes AttackAttributeInfo, FVector HitBoxVelocity)
{
	if (bHitEnemy) return;
	bHitEnemy = true;

	HitCollider->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	
	if (AFightingCharacter* EnemyCharacter = Cast<AFightingCharacter>(OtherActor->GetOwner()))
	{
		EnemyCharacter->GetCombatManager()->ProcessAttackAttributes(AttackAttributeInfo, FightingCharacterOwner, 10, LocalMoveDirection);
	}

	FightingCharacterOwner->GetEffectsManager()->Server_PlayHitEffect(GetActorLocation(), GetActorRotation());
}

