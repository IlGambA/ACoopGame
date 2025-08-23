// Fill out your copyright notice in the Description page of Project Settings.


#include "CharacterParentClass.h"

// Sets default values
ACharacterParentClass::ACharacterParentClass()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

// Called when the game starts or when spawned
void ACharacterParentClass::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void ACharacterParentClass::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

// Called to bind functionality to input
void ACharacterParentClass::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
	// Load Interaction Mapping Context
	if (APlayerController* PlayerController = Cast<APlayerController>(GetController()))
	{
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PlayerController->GetLocalPlayer()))
		{
			Subsystem->AddMappingContext(IMC_Interactions, 0);
		}
	}

	// Set up action bindings for UI navigation
	if (UEnhancedInputComponent* EIC = Cast<UEnhancedInputComponent>(InputComponent))
	{
		EIC->BindAction(IA_Right, ETriggerEvent::Triggered, this, &ACharacterParentClass::ForwardHandleRight);
		EIC->BindAction(IA_Left,  ETriggerEvent::Triggered, this, &ACharacterParentClass::ForwardHandleLeft);
		EIC->BindAction(IA_CloseWidget, ETriggerEvent::Triggered, this, &ACharacterParentClass::ForwardCloseWidget);
	}
}

void ACharacterParentClass::ForwardHandleLeft(const FInputActionValue& Value)
{
	if (ACoopPlayerController* PC = Cast<ACoopPlayerController>(GetController()))
	{
		PC->HandleLeft(Value);
	}
}

void ACharacterParentClass::ForwardHandleRight(const FInputActionValue& Value)
{
	if (ACoopPlayerController* PC = Cast<ACoopPlayerController>(GetController()))
	{
		PC->HandleRight(Value);
	}
}

void ACharacterParentClass::ForwardOpenWidget(const FInputActionValue& Value, FString WidgetName)
{
	// if (ACoopPlayerController* PC = Cast<ACoopPlayerController>(GetController()))
	// {
	// 	PC->HandleOpenWidget(Value, WidgetName);
	// }
}

void ACharacterParentClass::ForwardCloseWidget(const FInputActionValue& Value)
{
	if (ACoopPlayerController* PC = Cast<ACoopPlayerController>(GetController()))
	{
		PC->HandleCloseWidget(Value);
	}
}
