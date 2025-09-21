// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "CoopGame/Core/PlayerControllers/AgentPlayerController.h"
#include "Delegates/Delegate.h"
#include "KeypadWidget.generated.h"

/**
 * 
 */
class UTextBlock;
class UButton;
class ACoopPlayerController;

// Create a delegate function to execute somewhere when SendCode() function is called
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnCodeEntered, const TArray<int8>&, EnteredCode);

UCLASS(Blueprintable)
class COOPGAME_API UKeypadWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	FOnCodeEntered OnCodeEntered;	// Delegate event variable

protected:
	virtual bool Initialize() override;

private:
	UPROPERTY(meta = (BindWidget))
	UTextBlock* FirstSlotText;
	UPROPERTY(meta = (BindWidget))
	UTextBlock* SecondSlotText;
	UPROPERTY(meta = (BindWidget))
	UTextBlock* ThirdSlotText;
	UPROPERTY(meta = (BindWidget))
	UTextBlock* FourthSlotText;

	UPROPERTY(meta = (BindWidget))
	UButton* KeyButton1;
	UPROPERTY(meta = (BindWidget))
	UButton* KeyButton2;
	UPROPERTY(meta = (BindWidget))
	UButton* KeyButton3;
	UPROPERTY(meta = (BindWidget))
	UButton* KeyButton4;
	UPROPERTY(meta = (BindWidget))
	UButton* KeyButton5;
	UPROPERTY(meta = (BindWidget))
	UButton* KeyButton6;
	UPROPERTY(meta = (BindWidget))
	UButton* KeyButton7;
	UPROPERTY(meta = (BindWidget))
	UButton* KeyButton8;
	UPROPERTY(meta = (BindWidget))
	UButton* KeyButton9;
	UPROPERTY(meta = (BindWidget))
	UButton* KeyButton0;
	UPROPERTY(meta = (BindWidget))
	UButton* KeyButtonCancel;
	UPROPERTY(meta = (BindWidget))
	UButton* KeyButtonEnter;

	int MaxCodeNumbers;
	TArray <int8> InputCode;

	UPROPERTY()
	AAgentPlayerController* PcRef;

	void ButtonClickedHandler(const int32);
	void AddCodeNumber(const int32);
	void DisplayOnScreen(int32);
	void ClearCode();
	void SendCode();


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
