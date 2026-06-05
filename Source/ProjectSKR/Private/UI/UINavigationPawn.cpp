// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/UINavigationPawn.h"


// Sets default values
AUINavigationPawn::AUINavigationPawn()
{
 	// Set this pawn to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

// Called when the game starts or when spawned
void AUINavigationPawn::BeginPlay()
{
	Super::BeginPlay();
	
	MenuState = Cast<AMenusFightingGameState>(UGameplayStatics::GetGameState(GetWorld()));
	if (MenuState) {
		MenuState->OnMenuChange.AddDynamic(this, &AUINavigationPawn::OnMenuChange);
	}
}

void AUINavigationPawn::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
	PlayerController = Cast<APlayerController>(GetController());

	if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PlayerController->GetLocalPlayer())) {
		//GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Green, FString::Printf(TEXT("Sub")));
		Subsystem->ClearAllMappings();
		Subsystem->AddMappingContext(InputMapping, 0);
	}

	if (UEnhancedInputComponent* input = Cast<UEnhancedInputComponent>(PlayerInputComponent)) {
		
		AssignBinds(input);
	}
}

void AUINavigationPawn::Destroyed()
{
	if (MenuState && !IsDestoryed) {
		IsDestoryed = true;
		MenuState->RemoveController(this);
	}
}

// Called every frame
void AUINavigationPawn::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void AUINavigationPawn::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);

}

void AUINavigationPawn::AssignBinds(UEnhancedInputComponent* PlayerInput)
{
	PlayerInput->BindAction(ConfirmAction, ETriggerEvent::Started, this, &AUINavigationPawn::ConfirmSelect);
	PlayerInput->BindAction(BackAction, ETriggerEvent::Started, this, &AUINavigationPawn::BackSelect);
}

void AUINavigationPawn::ConfirmSelect(const FInputActionValue& Value) {
	if (MenuState) {
		MenuState->PlaySound(SelectSound);
	}
}

void AUINavigationPawn::BackSelect(const FInputActionValue& Value) {

	if (MenuState == nullptr) {
		if (PreviousLevel.IsNull()) 
			UGameplayStatics::OpenLevelBySoftObjectPtr(GetWorld(), PreviousLevel);
		return;
	}
	MenuState->PlaySound(BackSound);
	MenuState->ChangeMenuState(BackStatus);
}

void AUINavigationPawn::OnMenuChange(EMenuSatus Status)
{
	//GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Cyan, FString::Printf(TEXT("from state parent")));

	if (Status != MenuType) {
		//GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Red, FString::Printf(TEXT("Destroying %s"), *GetFName().ToString()));
		MenuState->OnMenuChange.RemoveDynamic(this, &AUINavigationPawn::OnMenuChange);
		Destroy();
	}
}