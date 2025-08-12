// Fill out your copyright notice in the Description page of Project Settings.


#include "../Widgets/DigitDisplayWidget.h"
#include "Components/Border.h"

void UDigitDisplayWidget::NativeConstruct()
{
	Super::NativeConstruct();
	if (ACoopPlayerController* PC = Cast<ACoopPlayerController>(GetOwningPlayer()))
	{
		PC->SetActiveDigitDisplay(this);
		LastGuess = "";
		PreviousGuess = "";
	}
}

void UDigitDisplayWidget::SetDigits(const TArray<int32>& Guess, const TArray<int32>& Secret)
{

	FString CurrentGuess;
	for (int32 Digit : Guess)
	{
		CurrentGuess += FString::FromInt(Digit);
	}

	PreviousGuess = LastGuess;
	LastGuess = CurrentGuess;

	if (HistoryText)
	{
		HistoryText->SetText(FText::FromString(PreviousGuess + TEXT("\n") + LastGuess));
	}
	
	ACoopPlayerController* PcRef = Cast<ACoopPlayerController>(GetOwningPlayer());
	// print pcref
	if (PcRef)
	{
		UE_LOG(LogTemp, Warning, TEXT("Hacker PC: %s"), *PcRef->GetName());
	}

	UE_LOG(LogTemp, Warning, TEXT("Guess Num: %d, Secret Num: %d"),
	Guess.Num(), Secret.Num());


	// log guess and secret arrays
	FString arrayOutput = TEXT("Guess: ");
	for (int32 i = 0; i < Guess.Num(); i++)
	{
		arrayOutput += FString::FromInt(Guess[i]);
	}
	GEngine->AddOnScreenDebugMessage(-1, 15.f, FColor::Cyan, arrayOutput);
	
	if (Guess.Num() != 4 || Secret.Num() != 4)
	{
		UE_LOG(LogTemp, Warning, TEXT("Guess or Secret is not 4 characters long."));
		return;
	}

	TArray<FLinearColor> BackgroundColors;
	BackgroundColors.Init(FLinearColor::Red, 4);
	
	for (int32 i = 0; i < 4; i++)
	{
		if (Guess[i] == Secret[i])
		{
			BackgroundColors[i] = FLinearColor::Green;
		}
	}
	
	for (int32 i = 0; i < 4; i++)
	{
		if (BackgroundColors[i] == FLinearColor::Green)
			continue; 

		for (int32 j = 0; j < 4; j++)
		{
			if (i != j && BackgroundColors[j] != FLinearColor::Green && Guess[i] == Secret[j])
			{
				BackgroundColors[i] = FLinearColor(1.0f, 0.5f, 0.0f, 0.8f);
				break;
			}
		}
	}
	
	for (int32 i = 0; i < 4; i++)
	{
		SetDigitVisual(i, Guess[i], BackgroundColors[i]);
	}
}


void UDigitDisplayWidget::SetDigitVisual(int32 Index, int32 DigitChar, const FLinearColor& BackgroundColor)
{
	UTextBlock* TextBlock = nullptr;
	UBorder* Border = nullptr;

	switch (Index)
	{
	case 0: TextBlock = Digit1; Border = DigitBorder1; break;
	case 1: TextBlock = Digit2; Border = DigitBorder2; break;
	case 2: TextBlock = Digit3; Border = DigitBorder3; break;
	case 3: TextBlock = Digit4; Border = DigitBorder4; break;
	default: return;
	}

	if (TextBlock)
	{
		TextBlock->SetText(FText::AsNumber(DigitChar));
	}

	if (Border)
	{
		Border->Background.TintColor = BackgroundColor;
	}
}

