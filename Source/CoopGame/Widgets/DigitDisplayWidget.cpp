// Fill out your copyright notice in the Description page of Project Settings.


#include "../Widgets/DigitDisplayWidget.h"

#include "InputBehavior.h"
#include "Blueprint/WidgetTree.h"
#include "Components/Border.h"
#include "CoopGame/Core/PlayerControllers/HackerPlayerController.h"

void UDigitDisplayWidget::NativeConstruct()
{
	Super::NativeConstruct();
	
	if (ACoopGameState* GameStateRef = Cast<ACoopGameState>(GetWorld()->GetGameState()))
	{
		for (int i = 0; i < GameStateRef->PuzzleSolution.Num(); i++)
		{
			UBorder* Border = WidgetTree->ConstructWidget<UBorder>(UBorder::StaticClass());
			UTextBlock* TextBox = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass());
			
			TextBox->SetText(FText::FromString(FString::FromInt(i)));
			TextBox->SetColorAndOpacity(FSlateColor(FLinearColor::White));
			TextBox->SetJustification(ETextJustify::Center);
			TextBox->SetFont(FSlateFontInfo(FPaths::EngineContentDir() / TEXT("Slate/Fonts/Roboto-Bold.ttf"), 72) );
			
			Border->SetBrushColor(FLinearColor::Black);
			Border->SetHorizontalAlignment(HAlign_Center);
			Border->SetVerticalAlignment(VAlign_Center);
			Border->SetContent(TextBox);
			
			UHorizontalBoxSlot* Slot = DigitsContainer1->AddChildToHorizontalBox(Border);
			Slot->SetSize(FSlateChildSize(ESlateSizeRule::Fill));
		}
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
	HistoryText->SetText(FText::FromString(PreviousGuess + TEXT("\n") + LastGuess));
	
	if (Guess.Num() != 4 || Secret.Num() != 4)
	{
		UE_LOG(LogTemp, Warning, TEXT("Guess or Secret is not 4 characters long."));
		return;
	}
	
	// Initialize background colors to red
	TArray<FLinearColor> BackgroundColors;
	BackgroundColors.Init(FLinearColor::Red, 4);

	// Set green background for correct digits
	for (int32 i = 0; i < 4; i++)
	{
		if (Guess[i] == Secret[i])
		{
			BackgroundColors[i] = FLinearColor::Green;
		}
	}
	
	for (int32 i = 0; i < 4; i++)
	{
		if (BackgroundColors[i] == FLinearColor::Green) continue;
		// Check for correct digits in the wrong position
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

