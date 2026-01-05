#include "CharacterMovement.h"
#include "GameFramework/Pawn.h"
#include "Engine/World.h"

void UCharacterMovement::Initialize(APawn* InPawn)
{
    OwningPawn = InPawn;
}

void UCharacterMovement::Tick(float DeltaTime)
{
    if (!OwningPawn) return;

    FVector Delta = FVector(CurrentVelocity.X, CurrentVelocity.Y, 0.f) * DeltaTime;
    OwningPawn->AddActorWorldOffset(Delta, true);
}

void UCharacterMovement::MoveForward(float Value)
{
    CurrentVelocity.X = Value * MoveSpeed;
}

void UCharacterMovement::MoveSide(float Value)
{
    CurrentVelocity.Y = Value * MoveSpeed;
}

void UCharacterMovement::DashInputX(float Value)
{
    DashStickInput.X = Value;
}

void UCharacterMovement::DashInputY(float Value)
{
    DashStickInput.Y = Value;
}

void UCharacterMovement::Dash()
{
    if (!OwningPawn || DashStickInput.IsNearlyZero()) return;

    FVector Dir = FVector(DashStickInput.X, DashStickInput.Y, 0.f).GetClampedToMaxSize(1.f);
    OwningPawn->AddActorWorldOffset(Dir * DashDistance, true);
}

void UCharacterMovement::Jump()
{
    if (!OwningPawn || !bIsGrounded) return;

    OwningPawn->AddActorWorldOffset(FVector(0.f, 0.f, JumpHeight), true);
    bIsGrounded = false;

    // Reset bIsGrounded when landing (line trace or OnHit in the pawn)
}
