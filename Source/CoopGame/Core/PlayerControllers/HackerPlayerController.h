// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CoopPlayerController.h"
#include "CoopGame/Widgets/DigitDisplayWidget.h"
#include "HackerPlayerController.generated.h"

/**
 * 
 */
UCLASS()
class COOPGAME_API AHackerPlayerController : public ACoopPlayerController
{
	GENERATED_BODY()
	
public:
	UFUNCTION(Client, Reliable)
	void ReceiveKeypadCode(const TArray<int32>& KeypadCode);
	
	UFUNCTION()
	void SetActiveDigitDisplay(UDigitDisplayWidget* Widget);

protected:
	UPROPERTY()
	UDigitDisplayWidget* DigitDisplayWidgetRef;
};
