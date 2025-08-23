// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CoopPlayerController.h"
#include "CoopGame/Widgets/DigitDisplayWidget.h"
#include "CoopGame/Characters/Hacker/HackerCharacter.h"
#include "CoopGame/Widgets/HackerLaserPuzzleWidget.h"
#include "HackerPlayerController.generated.h"

/**
 * 
 */
UCLASS()
class COOPGAME_API AHackerPlayerController : public ACoopPlayerController
{
	GENERATED_BODY()

	AHackerPlayerController();

	virtual void BeginPlay() override;
	
public:
	UFUNCTION(Client, Reliable)
	void ReceiveKeypadCode(const TArray<int32>& KeypadCode);
	
	UFUNCTION()
	void SetActiveDigitDisplay(UDigitDisplayWidget* Widget);
	void HandleOpenPuzzle2Widget(const FInputActionValue& Value);

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "UI")
	TSubclassOf<UGameWidgetParentClass> CameraWidgetClass;

protected:
	UPROPERTY()
	UDigitDisplayWidget* DigitDisplayWidgetRef;
};
