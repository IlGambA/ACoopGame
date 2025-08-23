// Fill out your copyright notice in the Description page of Project Settings.


#include "HackerPlayerController.h"

#include "EnhancedInputSubsystems.h"
#include "CoopGame/Characters/Hacker/HackerCharacter.h"


AHackerPlayerController::AHackerPlayerController()
{
	UE_LOG( LogTemp, Warning, TEXT("HackerPlayerController Constructor"));
	static ConstructorHelpers::FClassFinder<UUserWidget> WidgetBP(TEXT("/Game/CoopGame/Widgets/ThirdPuzzle/WBP_HackerLaserCameraWidget"));
	if (WidgetBP.Succeeded())
	{
		WidgetClass = WidgetBP.Class;
	}
}

void AHackerPlayerController::ReceiveKeypadCode_Implementation(const TArray<int32>& KeypadCode)
{
	ACoopGameState* GameStateRef = Cast<ACoopGameState>(GetWorld()->GetGameState());
	UE_LOG(LogTemp, Warning, TEXT(" Array size Client: %d"), GameStateRef->PuzzleSolution.Num());
	if (GEngine)
	{
		
		if (!DigitDisplayWidgetRef && !IsValid(DigitDisplayWidgetRef))
		{
			GEngine->AddOnScreenDebugMessage(-1, 15.f, FColor::Red, TEXT("DigitDisplayWidgetRef not Instantiated"));
			return;
		}

		UE_LOG(LogTemp, Warning, TEXT("DigitDisplayWidgetRef is %s"), 
			DigitDisplayWidgetRef ? TEXT("VALID") : TEXT("NULL"));
		
		DigitDisplayWidgetRef->SetDigits(KeypadCode, GameStateRef->PuzzleSolution);
	}
}

void AHackerPlayerController::BeginPlay()
{
	Super::BeginPlay();
}

void AHackerPlayerController::SetActiveDigitDisplay(UDigitDisplayWidget* Widget)
{
	DigitDisplayWidgetRef = Widget;
}

