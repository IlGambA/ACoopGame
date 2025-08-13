// Fill out your copyright notice in the Description page of Project Settings.


#include "CoopPlayerController.h"
#include "Engine/Engine.h"
#include "GameFramework/PlayerState.h"
#include "../Core/GameModes/GameplayGameMode.h"
#include "CoopGame/Widgets/DigitDisplayWidget.h"
#include "../Core/Puzzle/KeycodePuzzle.h"
#include "../Core/CoopGameState.h"


void ACoopPlayerController::Say(const FString& Message)
{
	if (Message.IsEmpty())
	{
		return;
	}
	Server_SendMessage(Message);
}
void ACoopPlayerController::OnRep_PlayerState()
{
	BP_OnRep_PlayerState();
}

void ACoopPlayerController::Server_SendMessage_Implementation(const FString& Message)
{
	UWorld* World = GetWorld();
	if (!World) return;
	
	APlayerState* SenderPlayerState = GetPlayerState<APlayerState>();

	if (!SenderPlayerState)
	{
		UE_LOG(LogTemp, Warning, TEXT("Server_SendMessage: PlayerState is null for a controller. Cannot get sender name."));
		return; 
	}

	const FString SenderName = SenderPlayerState->GetPlayerName();

	for (FConstPlayerControllerIterator It = World->GetPlayerControllerIterator(); It; ++It)
	{
		ACoopPlayerController* TargetPC = Cast<ACoopPlayerController>(It->Get());

		if (TargetPC && TargetPC != this)
		{
			TargetPC->Client_ReceiveMessage(Message, SenderName);
		}
	}
}

void ACoopPlayerController::Client_ReceiveMessage_Implementation(const FString& Message, const FString& SenderName)
{
	if (GEngine)
	{
		const FString FinalMessage = FString::Printf(TEXT("[%s] dice: %s"), *SenderName, *Message);
		GEngine->AddOnScreenDebugMessage(-1, 15.f, FColor::Cyan, FinalMessage);
	}
}

void ACoopPlayerController::Server_SendCodeData_Implementation(const TArray<int32>& array)
{
	UWorld* world = GetWorld();
	if (!world) return;

	for (FConstPlayerControllerIterator it = world->GetPlayerControllerIterator(); it; ++it)
	{
		ACoopPlayerController* otherPC = Cast<ACoopPlayerController>(it->Get());

		if (otherPC && otherPC != this)
		{
			otherPC->Client_ReceiveCodeData(array);
		}
	}
	Server_CheckSentCode(array);
}
void ACoopPlayerController::Client_ReceiveCodeData_Implementation(const TArray<int32>& array)
{
	ACoopGameState* GameStateRef = Cast<ACoopGameState>(GetWorld()->GetGameState());
	UE_LOG(LogTemp, Warning, TEXT(" Array size Client: %d"), GameStateRef->PuzzleSolution.Num());
	if (GEngine)
	{
		
		if (!DigitDisplayWidgetRef && !IsValid(DigitDisplayWidgetRef))
		{
			GEngine->AddOnScreenDebugMessage(-1, 15.f, FColor::Red, TEXT("DigitDisplayWidgetRef not Instantiated"));
			return;
		}

		UE_LOG(LogTemp, Warning, TEXT("DigitDisplayWidgetRef is %s"), 
			DigitDisplayWidgetRef ? TEXT("VALID") : TEXT("NULL"));
		
		DigitDisplayWidgetRef->SetDigits(array, GameStateRef->PuzzleSolution);
	}
}

void ACoopPlayerController::Server_CheckSentCode_Implementation(const TArray<int32>& array)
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

void ACoopPlayerController::Multicast_ShowDebugMessage_Implementation(const FString& Message)
{
	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Red, Message);
	}
}

void ACoopPlayerController::SetActiveDigitDisplay(UDigitDisplayWidget* Widget)
{
	DigitDisplayWidgetRef = Widget;
}
