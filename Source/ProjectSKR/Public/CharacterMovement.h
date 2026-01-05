#pragma once

#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h"
#include "CharacterMovement.generated.h"

UCLASS(Blueprintable)
class MYPROJECT_API UCharacterMovement : public UObject
{
    GENERATED_BODY()

public:
    // Initialize with owning pawn
    void Initialize(class APawn* InPawn);

    // Input functions
    void MoveForward(float Value);
    void MoveSide(float Value);
    void Jump();
    void Dash();
    void DashInputX(float Value);
    void DashInputY(float Value);

    // Tick function to update movement
    void Tick(float DeltaTime);

    // Configurable properties
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Movement")
    float MoveSpeed = 600.f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Movement")
    float JumpHeight = 300.f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Movement")
    float DashDistance = 600.f;

private:
    APawn* OwningPawn;

    FVector CurrentVelocity;
    FVector2D DashStickInput;

    bool bIsGrounded = true;
};
