// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "KeypadWidget.generated.h"

/**
 * 
 */
class UTextBlock;
class UButton;
class ACoopPlayerController;

UCLASS(Blueprintable)
class COOPGAME_API UKeypadWidget : public UUserWidget
{
	GENERATED_BODY()
protected:
	virtual bool Initialize() override;

private:
	UPROPERTY(meta = (BindWidget))
	UTextBlock* firstSlotText;
	UPROPERTY(meta = (BindWidget))
	UTextBlock* secondSlotText;
	UPROPERTY(meta = (BindWidget))
	UTextBlock* thirdSlotText;
	UPROPERTY(meta = (BindWidget))
	UTextBlock* fourthSlotText;

	UPROPERTY(meta = (BindWidget))
	UButton* keyButton1;
	UPROPERTY(meta = (BindWidget))
	UButton* keyButton2;
	UPROPERTY(meta = (BindWidget))
	UButton* keyButton3;
	UPROPERTY(meta = (BindWidget))
	UButton* keyButton4;
	UPROPERTY(meta = (BindWidget))
	UButton* keyButton5;
	UPROPERTY(meta = (BindWidget))
	UButton* keyButton6;
	UPROPERTY(meta = (BindWidget))
	UButton* keyButton7;
	UPROPERTY(meta = (BindWidget))
	UButton* keyButton8;
	UPROPERTY(meta = (BindWidget))
	UButton* keyButton9;
	UPROPERTY(meta = (BindWidget))
	UButton* keyButton0;
	UPROPERTY(meta = (BindWidget))
	UButton* keyButtonCancel;
	UPROPERTY(meta = (BindWidget))
	UButton* keyButtonEnter;

	int maxCodeNumbers;
	TArray <int32> inputCode;

	UPROPERTY()
	ACoopPlayerController* pcRef;


	void buttonClickedHandler(const int32);
	void addCodeNumber(const int32);
	void displayOnScreen(int32);
	void clear();
	void sendCode();


	UFUNCTION()
	void OnButton0Clicked();
	UFUNCTION()
	void OnButton1Clicked();
	UFUNCTION()
	void OnButton2Clicked();
	UFUNCTION()
	void OnButton3Clicked();
	UFUNCTION()
	void OnButton4Clicked();
	UFUNCTION()
	void OnButton5Clicked();
	UFUNCTION()
	void OnButton6Clicked();
	UFUNCTION()
	void OnButton7Clicked();
	UFUNCTION()
	void OnButton8Clicked();
	UFUNCTION()
	void OnButton9Clicked();
	UFUNCTION()
	void OnButtonEnterClicked();
	UFUNCTION()
	void OnButtonCancelClicked();

	

	

};
