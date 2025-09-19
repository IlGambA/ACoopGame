// Fill out your copyright notice in the Description page of Project Settings.

#include "HackerCharacter.h"

#include "CoopGame/Core/PlayerControllers/HackerPlayerController.h"

// Sets default values
AHackerCharacter::AHackerCharacter()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

// Called when the game starts or when spawned
void AHackerCharacter::BeginPlay()
{
	Super::BeginPlay();
}

// Called every frame
void AHackerCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

// Called to bind functionality to input
void AHackerCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
	if (UEnhancedInputComponent* EIC = Cast<UEnhancedInputComponent>(InputComponent))
	{
		// TODO removed once hacker generic UI is ready
		EIC->BindAction(IA_OpenPuzzle1Widget, ETriggerEvent::Started, this, &AHackerCharacter::ForwardOpenPuzzle1Widget);
		EIC->BindAction(IA_OpenPuzzle2Widget, ETriggerEvent::Started, this, &AHackerCharacter::ForwardOpenPuzzle2Widget);
		EIC->BindAction(IA_OpenPuzzle3Widget, ETriggerEvent::Started, this, &AHackerCharacter::ForwardOpenPuzzle3Widget);
	}
}

void AHackerCharacter::ForwardOpenPuzzle1Widget(const FInputActionValue& Value)
{
	UE_LOG( LogTemp, Warning, TEXT("HackerCharacter::ForwardOpenPuzzle1Widget"));
	if (AHackerPlayerController* PC = Cast<AHackerPlayerController>(GetController()))
	{
		PC->HandleOpenWidget(Value, GameUserWidget::DigitPuzzleWidget);
	}
}

void AHackerCharacter::ForwardOpenPuzzle2Widget(const FInputActionValue& Value)
{
	UE_LOG( LogTemp, Warning, TEXT("HackerCharacter::ForwardOpenPuzzle2Widget"));
	if (AHackerPlayerController* PC = Cast<AHackerPlayerController>(GetController()))
	{
		PC->HandleOpenWidget(Value, GameUserWidget::HackerLaserMonitor);
	}
}

void AHackerCharacter::ForwardOpenPuzzle3Widget(const FInputActionValue& Value)
{
	UE_LOG( LogTemp, Warning, TEXT("HackerCharacter::ForwardOpenPuzzle3Widget"));
	if (AHackerPlayerController* PC = Cast<AHackerPlayerController>(GetController()))
	{
		PC->HandleOpenWidget(Value, GameUserWidget::SoundPuzzleWidget);
	}
}


