// Fill out your copyright notice in the Description page of Project Settings.


#include "AgentPlayerController.h"

#include "HackerPlayerController.h"

void AAgentPlayerController::Server_CheckSentCode_Implementation(const TArray<int32>& array)
{
	AGameplayGameMode* GameModeRef = Cast<AGameplayGameMode>(GetWorld()->GetAuthGameMode());
	ACoopGameState* GameStateRef = Cast<ACoopGameState>(GetWorld()->GetGameState());
	UE_LOG(LogTemp, Warning, TEXT(" Array size Server: %d"), GameStateRef->PuzzleSolution.Num());

	bool result = GameModeRef->CodePuzzleRef->CheckSolution(array, GameStateRef->PuzzleSolution); //getting puzzle code generated from gameMode (cambiare la location di checkSolution? metterlo direttamente nel gamemode?)
	if (result)
	{
		Multicast_ShowDebugMessage(TEXT("Door Unlocked")); //Placeholder for unlock door function
	}
	
}

void AAgentPlayerController::Server_SendCodeData_Implementation(const TArray<int32>& array)
{
	UWorld* world = GetWorld();
	if (!world) return;

	for (FConstPlayerControllerIterator it = world->GetPlayerControllerIterator(); it; ++it)
	{
		AHackerPlayerController* otherPC = Cast<AHackerPlayerController>(it->Get());

		if (IsValid(otherPC))
		{
			otherPC->ReceiveKeypadCode(array);
		}
	}
	Server_CheckSentCode(array);
}