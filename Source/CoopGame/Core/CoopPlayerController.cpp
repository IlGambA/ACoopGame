// Fill out your copyright notice in the Description page of Project Settings.


#include "CoopPlayerController.h"
#include "Engine/Engine.h"
#include "GameFramework/PlayerState.h"
#include "../Core/GameModes/GameplayGameMode.h"
#include "CoopGame/Widgets/DigitDisplayWidget.h"
#include "../Core/Puzzle/KeycodePuzzle.h"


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
	AGameplayGameMode* gameModeRef = Cast<AGameplayGameMode>(GetWorld()->GetAuthGameMode());
	TArray<int32> test = {1,2,3,4};
	
	if (GEngine)
	{
		
		if (!DigitDisplayWidgetRef && !IsValid(DigitDisplayWidgetRef))
		{
			GEngine->AddOnScreenDebugMessage(-1, 15.f, FColor::Red, TEXT("DigitDisplayWidgetRef not Instantiated"));
		}
		else
		{
			GEngine->AddOnScreenDebugMessage(-1, 15.f, FColor::Red, TEXT("DigitDisplayWidgetRef valid"));
			DigitDisplayWidgetRef->SetDigits(array, test);
		}
		
		for (int i : array)
		{
			const FString arrayOutput = FString::Printf(TEXT("Input player 1: %d"), i);
			GEngine->AddOnScreenDebugMessage(-1, 15.f, FColor::Cyan, arrayOutput);
		}
	}
	
}
void ACoopPlayerController::Server_CheckSentCode_Implementation(const TArray<int32>& array)
{
	AGameplayGameMode* gameModeRef = Cast<AGameplayGameMode>(GetWorld()->GetAuthGameMode());
	
	bool result = gameModeRef->CodePuzzleRef->CheckSolution(array, gameModeRef->CodePuzzleRef->PuzzleCodeSolution); //getting puzzle code generated from gameMode (cambiare la location di checkSolution? metterlo direttamente nel gamemode?)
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
