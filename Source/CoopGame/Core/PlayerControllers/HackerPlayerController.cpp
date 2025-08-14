// Fill out your copyright notice in the Description page of Project Settings.


#include "HackerPlayerController.h"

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

void AHackerPlayerController::SetActiveDigitDisplay(UDigitDisplayWidget* Widget)
{
	DigitDisplayWidgetRef = Widget;
}