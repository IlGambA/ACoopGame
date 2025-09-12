// Fill out your copyright notice in the Description page of Project Settings.

#include "AgentPlayerController.h"
#include "HackerPlayerController.h"

void AAgentPlayerController::Server_CheckSentCode_Implementation(const TArray<int32>& Array, const GameUserWidget widget)
{
	AGameplayGameMode* GameModeRef = Cast<AGameplayGameMode>(GetWorld()->GetAuthGameMode());
	ACoopGameState* GameStateRef = Cast<ACoopGameState>(GetWorld()->GetGameState());
	UE_LOG(LogTemp, Warning, TEXT(" Array size Server: %d"), GameStateRef->PuzzleSolution.Num());

	if (GameModeRef && GameStateRef)
	{
		switch (widget)
		{
		case GameUserWidget::DigitPuzzleWidget:
			if (GameModeRef->CodePuzzleRef->CheckSolution(Array, GameStateRef->PuzzleSolution))
			{
				Multicast_ShowDebugMessage(TEXT("Door Unlocked")); //Placeholder for unlock door function
			}
			break;
		case GameUserWidget::SoudPuzzleWidget:
			break;
		default:
			break;
		}
	}
	
	
	
}

void AAgentPlayerController::SendArrayCode_Implementation(const TArray<int32>& Array, const GameUserWidget widget)
{
	if (!GetWorld()) return;
	
	AHackerPlayerController* HackerPC = Cast<ACoopGameState>(GetWorld()->GetGameState())->HackerPlayerController;

	if (IsValid(HackerPC))
	{
		HackerPC->ReceiveArrayCode(Array, widget);
	}
	
	Server_CheckSentCode(Array, widget);
}