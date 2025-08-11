// Fill out your copyright notice in the Description page of Project Settings.


#include "../Widgets/DigitDisplayWidget.h"

#include "Components/Border.h"
#include "Components/TextBlock.h"

void UDigitDisplayWidget::NativeConstruct()
{
	Super::NativeConstruct();
}

void UDigitDisplayWidget::SetDigits(const FString& Guess, const TArray<int32>& Secret)
{
	if (Guess.Len() != 4 || Secret.Num() != 4)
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
				BackgroundColors[i] = FLinearColor(1.0f, 0.5f, 0.0f, 1.0f);
				break;
			}
		}
	}
	
	for (int32 i = 0; i < 4; i++)
	{
		SetDigitVisual(i, Guess[i], BackgroundColors[i]);
	}
}


void UDigitDisplayWidget::SetDigitVisual(int32 Index, TCHAR DigitChar, const FLinearColor& BackgroundColor)
{
	UTextBlock* TextBlock = nullptr;
	UBorder* Border = nullptr;

	switch (Index)
	{
	case 0: TextBlock = DigitText1; break;
	case 1: TextBlock = DigitText2; break;
	case 2: TextBlock = DigitText3; break;
	case 3: TextBlock = DigitText4; break;
	default: return;
	}

	if (TextBlock)
	{
		TextBlock->SetText(FText::FromString(FString::Chr(DigitChar)));
	}

	if (Border)
	{
		Border->SetBrushColor(BackgroundColor);
	}
}
