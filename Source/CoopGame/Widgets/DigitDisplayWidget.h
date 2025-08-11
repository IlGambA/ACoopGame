// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Components/EditableTextBox.h"
#include "CoopGame/Core/CoopPlayerController.h"
#include "DigitDisplayWidget.generated.h"

/**
 * 
 */

UCLASS()
class COOPGAME_API UDigitDisplayWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable)
	void SetDigits(const TArray<int32>& Guess, const TArray<int32>& Secret);

protected:
	virtual void NativeConstruct() override;
	
	UPROPERTY(meta = (BindWidget))
	UEditableTextBox* Digit1;

	UPROPERTY(meta = (BindWidget))
	UEditableTextBox* Digit2;

	UPROPERTY(meta = (BindWidget))
	UEditableTextBox* Digit3;

	UPROPERTY(meta = (BindWidget))
	UEditableTextBox* Digit4;
	
	// UPROPERTY(meta = (BindWidget))
	// UBorder* DigitBorder1;
	//
	// UPROPERTY(meta = (BindWidget))
	// UBorder* DigitBorder2;
	//
	// UPROPERTY(meta = (BindWidget))
	// UBorder* DigitBorder3;
	//
	// UPROPERTY(meta = (BindWidget))
	// UBorder* DigitBorder4;

private:
	void SetDigitVisual(int32 Index, int32 DigitChar, const FLinearColor& BackgroundColor);
};
