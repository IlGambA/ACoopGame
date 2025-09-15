// Fill out your copyright notice in the Description page of Project Settings.

#include "AgentPlayerController.h"
#include "HackerPlayerController.h"
#include "CoopGame/Core/GameModes/GameplayGameMode.h"
#include "CoopGame/Core/Puzzle/KeycodePuzzle.h"


void AAgentPlayerController::Server_CheckSentCode_Implementation(const TArray<int32>& Array)
{
	AGameplayGameMode* GameModeRef = Cast<AGameplayGameMode>(GetWorld()->GetAuthGameMode());
	ACoopGameState* GameStateRef = Cast<ACoopGameState>(GetWorld()->GetGameState());
	UE_LOG(LogTemp, Warning, TEXT(" Array size Server: %d"), GameStateRef->PuzzleSolution.Num());

	if (GameModeRef->CodePuzzleRef->CheckSolution(Array, GameStateRef->PuzzleSolution))
	{
		Multicast_ShowDebugMessage(TEXT("Door Unlocked")); //Placeholder for unlock door function
	}
	
}

void AAgentPlayerController::SendKeypadCode_Implementation(const TArray<int32>& Array)
{
	if (!GetWorld()) return;
	
	AHackerPlayerController* HackerPC = Cast<ACoopGameState>(GetWorld()->GetGameState())->HackerPlayerController;

	if (IsValid(HackerPC))
	{
		HackerPC->ReceiveKeypadCode(Array);
	}
	
	Server_CheckSentCode(Array);
}