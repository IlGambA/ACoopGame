// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameWidgetParentClass.h"
#include "Components/Border.h"
#include "Components/HorizontalBoxSlot.h"
#include "Components/CanvasPanel.h"
#include "Components/HorizontalBox.h"
#include "Components/TextBlock.h"
#include "DigitDisplayWidget.generated.h"

/**
 * 
 */

UCLASS()
class COOPGAME_API UDigitDisplayWidget : public UGameWidgetParentClass
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable)
	void SetDigits(const TArray<int32>& Guess, const TArray<int32>& Secret);
protected:
	virtual void NativeConstruct() override;

	UPROPERTY(meta = (BindWidget))
	UHorizontalBox* DigitsContainer1;
	
	UPROPERTY(meta = (BindWidget))
	UTextBlock* Digit1;

	UPROPERTY(meta = (BindWidget))
	UTextBlock* Digit2;

	UPROPERTY(meta = (BindWidget))
	UTextBlock* Digit3;

	UPROPERTY(meta = (BindWidget))
	UTextBlock* Digit4;
	
	UPROPERTY(meta = (BindWidget))
	UBorder* DigitBorder1;
	
	UPROPERTY(meta = (BindWidget))
	UBorder* DigitBorder2;
	
	UPROPERTY(meta = (BindWidget))
	UBorder* DigitBorder3;
	
	UPROPERTY(meta = (BindWidget))
	UBorder* DigitBorder4;

	UPROPERTY(meta = (BindWidget))
	UTextBlock* HistoryText;

	FString LastGuess;
	FString PreviousGuess;

private:
	void SetDigitVisual(int32 Index, int32 DigitChar, const FLinearColor& BackgroundColor);
};
