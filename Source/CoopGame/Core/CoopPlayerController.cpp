// Fill out your copyright notice in the Description page of Project Settings.


#include "CoopPlayerController.h"

#include "CoopGame/Widgets/DigitDisplayWidget.h"
#include "Engine/Engine.h"
#include "GameFramework/PlayerState.h"
#include "GameModes/GameplayGameMode.h"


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

void ACoopPlayerController::Server_SendArrayData_Implementation(const TArray<int32>& array)
{
	UWorld* world = GetWorld();
	if (!world) return;

	for (FConstPlayerControllerIterator it = world->GetPlayerControllerIterator(); it; ++it)
	{
		ACoopPlayerController* otherPC = Cast<ACoopPlayerController>(it->Get());

		if (otherPC && otherPC != this)
		{
			otherPC->Client_ReceiveArrayData(array);
		}
	}
}
void ACoopPlayerController::Client_ReceiveArrayData_Implementation(const TArray<int32>& array)
{
	AGameplayGameMode* GM = GetWorld() ? GetWorld()->GetAuthGameMode<AGameplayGameMode>() : nullptr;
	if (!GM) return;
	
	if (GM->CurrentPuzzle == EPuzzleType::RoomTemperatureIQ && DigitDisplayWidgetRef)
	{
		if (array.Num() == 4)
		{
			FString Guess;
			for (int32 Num : array)
			{
				Guess.AppendInt(Num);
			}
	
			DigitDisplayWidgetRef->SetDigits(Guess, GM->puzzleCodeSolution); 
		}
	}
	else
	{
		if (GEngine)
		{
			for (int i : array)
			{
				const FString arrayOutput = FString::Printf(TEXT("Input player 1: %d"), i);
				GEngine->AddOnScreenDebugMessage(-1, 15.f, FColor::Cyan, arrayOutput);
			}
		}
	}
}

void ACoopPlayerController::SetActiveDigitDisplay(UDigitDisplayWidget* Widget)
{
	DigitDisplayWidgetRef = Widget;
}

