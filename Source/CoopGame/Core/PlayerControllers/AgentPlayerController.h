// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CoopPlayerController.h"
#include "../Puzzle/KeycodePuzzle.h"
#include "AgentPlayerController.generated.h"

/**
 * 
 */
UCLASS()
class COOPGAME_API AAgentPlayerController : public ACoopPlayerController
{
	GENERATED_BODY()

public:
	UFUNCTION(Server, Reliable)
	void SendKeypadCode(const TArray<int32>& Array );

private:
	UFUNCTION(Server, Reliable)
	void Server_CheckSentCode(const TArray<int32>& Array);
};
