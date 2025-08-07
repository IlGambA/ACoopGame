// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "DigitDisplayWidget.generated.h"

/**
 * 
 */
UCLASS()
class COOPGAME_API UDigitDisplayWidget : public UUserWidget
{
	GENERATED_BODY()

private:
	UPROPERTY()
	TArray<int32> secretCombination;

public:
	UFUNCTION()
	void SetSecretCombination(TArray<int32> combination);
	
};
