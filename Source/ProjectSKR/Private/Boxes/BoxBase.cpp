// Fill out your copyright notice in the Description page of Project Settings.


#include "Boxes/BoxBase.h"
#include "Components/BoxComponent.h"
#include "DrawDebugHelpers.h"
#include "Characters/FightingCharacter.h"
#include "Kismet/KismetMathLibrary.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Net/UnrealNetwork.h"
#include "ProjectSKR/DebugMacros.h"


// Sets default values
ABoxBase::ABoxBase()
{
	PrimaryActorTick.bCanEverTick = true;
	bReplicates = true;
	BoxCollider = CreateDefaultSubobject<UBoxComponent>(TEXT("BoxCollider"));
	RootComponent = BoxCollider;
	DebugColor = FColor::Purple;
	bAlwaysRelevant = false;
	BoxCollider->SetCollisionProfileName(FName("OverlapAllDynamic"));
}


void ABoxBase::Server_ChangeDebugColor_Implementation(const FColor& Color)
{
	DebugColor = Color;
}

// Called when the game starts or when spawned
void ABoxBase::BeginPlay()
{
	Super::BeginPlay();
	SetReplicateMovement(true);
	BoxCollider->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	Wakeup();
	DisableActor();
	
}

void ABoxBase::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(ABoxBase, BoxExtents);
	DOREPLIFETIME(ABoxBase, DebugColor);
}

// Called every frame
void ABoxBase::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

#if WITH_EDITOR
	DrawDebugBoxes(DebugColor);
#endif

	if (FightingCharacterOwner)
	{
		BoxCollider->SetWorldRotation(FightingCharacterOwner->GetActorForwardVector().Rotation());
	}
}


void ABoxBase::Server_SetBoxSize_Implementation(FVector Size)
{
	BoxExtents = Size;
	OnRep_BoxExtents();
}

void ABoxBase::InitializeBox(const FBoxInfo& BoxInfo, AFightingCharacter* FightingCharacter, int IndexInSet, int IndexInInfo, UFightingCharacterDataAsset* DataAsset)
{
	SetOwner(FightingCharacter);
	SetInstigator(FightingCharacter);
	CurrentBoxInfo = BoxInfo;
	InfoIndex = IndexInInfo;
	BoxSetIndex = IndexInSet;
	FightingCharacterOwner = FightingCharacter;
	
	CurrentDataAsset = DataAsset;
	// Set Location and Size
	if (FightingCharacter->HasAuthority())
		Server_SetBoxSize(BoxInfo.BoxSize);

	FAttachmentTransformRules Rules(EAttachmentRule::KeepWorld, EAttachmentRule::KeepWorld, EAttachmentRule::KeepWorld, false);
	AttachToComponent(FightingCharacter->GetMesh(), Rules, BoxInfo.BoxAttachmentBone);

	FVector AdjustedOffset(FVector::Zero());
	FVector LocalOffset = BoxInfo.LocalOffset;
	if (AdjustedOffset.IsNearlyZero()) 
	{
		AdjustedOffset = FVector(0.001f, 0.001f, 0.001f);
	}
	AdjustedOffset = GetOwner()->GetActorForwardVector() * LocalOffset.X;
	AdjustedOffset += GetOwner()->GetActorRightVector() * LocalOffset.Y;
	AdjustedOffset += GetOwner()->GetActorUpVector() * LocalOffset.Z;
	
	SetActorRelativeLocation(FVector::Zero());
	AddActorWorldOffset(AdjustedOffset);
}

void ABoxBase::OnRep_BoxExtents()
{
	BoxCollider->SetBoxExtent(BoxExtents);
}

void ABoxBase::DisableActor()
{
	if (!BoxCollider->IsValidLowLevel())
		return;
	
	SetReplicateMovement(false);

	DetachFromActor(FDetachmentTransformRules::KeepWorldTransform);

	/*if (BoxCollider->IsValidLowLevel() && BoxCollider->IsRegistered())
	{
		BoxCollider->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	}*/

	SetActorEnableCollision(false);
	SetActorHiddenInGame(true);
	SetActorTickEnabled(false);

	CurrentDataAsset = nullptr;
	SetNetDormancy(DORM_DormantAll);
}

void ABoxBase::EnableActor()
{
	SetReplicateMovement(true);
	SetNetDormancy(DORM_Awake);
	ForceNetUpdate();
	SetActorHiddenInGame(false);
	SetActorTickEnabled(true);
	SetActorEnableCollision(true);
}

void ABoxBase::DrawDebugBoxes(FColor Color)
{
	if (!IsActorTickEnabled() || IsHidden()) return;
	
	if (GetInstigator())
	{
		SetActorRotation(GetInstigator()->GetActorForwardVector().Rotation());
		if (!HasAuthority() || GetNetMode() == NM_ListenServer)
		{
			UKismetSystemLibrary::DrawDebugBox(GetWorld(), BoxCollider->GetComponentLocation(), BoxCollider->GetScaledBoxExtent(), Color, GetActorRotation());
		}
		else
		{
			UKismetSystemLibrary::DrawDebugBox(GetWorld(), BoxCollider->GetComponentLocation(), BoxCollider->GetScaledBoxExtent(), FColor::Green, GetActorRotation());
		}
	}

	if (CurrentDataAsset)
	{
		if (BoxSetIndex < 0 || BoxSetIndex >= CurrentDataAsset->BoxSets.Num())
		{
			return;
		}
		
		FBoxInfo DebugBoxInfo = CurrentDataAsset->BoxSets[BoxSetIndex].BoxInfos[InfoIndex];
		if (LastBoneOffset != DebugBoxInfo.LocalOffset)
		{
			FVector AdjustedOffset(FVector::Zero());
			FVector LocalOffset = DebugBoxInfo.LocalOffset;
			if (AdjustedOffset.IsNearlyZero()) 
			{
				AdjustedOffset = FVector(0.001f, 0.001f, 0.001f);
			}
			APawn* InstigatorPawn = GetInstigator();
			AdjustedOffset = InstigatorPawn->GetActorForwardVector() * LocalOffset.X;
			AdjustedOffset += InstigatorPawn->GetActorRightVector() * LocalOffset.Y;
			AdjustedOffset += InstigatorPawn->GetActorUpVector() * LocalOffset.Z;
		
			SetActorRelativeLocation(FVector::Zero());
			AddActorWorldOffset(AdjustedOffset);
			LastBoneOffset = LocalOffset;
		}
		
		if (BoxExtents != DebugBoxInfo.BoxSize && FightingCharacterOwner->HasAuthority())
		{
			Server_SetBoxSize(DebugBoxInfo.BoxSize);
		}
	}

	
}

void ABoxBase::Wakeup()
{
	SetReplicateMovement(true);
	SetNetDormancy(DORM_Awake);
	ForceNetUpdate();
	SetActorHiddenInGame(false);
	SetActorTickEnabled(true);
	SetActorEnableCollision(true);
}

void ABoxBase::OnRep_BoxEnabled()
{
	if (!bBoxEnabled)
	{
		DisableActor();	
	}
	else
	{
		EnableActor();
	}
}

void ABoxBase::Server_SetBoxEnabled_Implementation(bool Enable)
{
	bBoxEnabled = Enable;

	if (bBoxEnabled)
	{
		EnableActor();
	}
	else
	{
		DisableActor();
	}
}


