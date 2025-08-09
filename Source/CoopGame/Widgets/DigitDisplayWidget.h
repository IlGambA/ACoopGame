// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "DigitDisplayWidget.generated.h"

/**
 * 
 */

UCLASS()
class YOURGAME_API UDigitDisplayWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable)
	void SetDigits(const FString& Guess, const FString& Secret);

protected:
	virtual void NativeConstruct() override;
	
	UPROPERTY(meta = (BindWidget))
	UTextBlock* DigitText1;

	UPROPERTY(meta = (BindWidget))
	UTextBlock* DigitText2;

	UPROPERTY(meta = (BindWidget))
	UTextBlock* DigitText3;

	UPROPERTY(meta = (BindWidget))
	UTextBlock* DigitText4;
	
	UPROPERTY(meta = (BindWidget))
	UBorder* DigitBorder1;

	UPROPERTY(meta = (BindWidget))
	UBorder* DigitBorder2;

	UPROPERTY(meta = (BindWidget))
	UBorder* DigitBorder3;

	UPROPERTY(meta = (BindWidget))
	UBorder* DigitBorder4;

private:
	void SetDigitVisual(int32 Index, TCHAR DigitChar, const FLinearColor& BackgroundColor);
};
