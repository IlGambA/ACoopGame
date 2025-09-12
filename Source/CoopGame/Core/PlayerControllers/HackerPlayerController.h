// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CoopPlayerController.h"
#include "CoopGame/Characters/Hacker/HackerCharacter.h"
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
	void ReceiveArrayCode(const TArray<int32>& Array, const GameUserWidget widget);

protected:

};
