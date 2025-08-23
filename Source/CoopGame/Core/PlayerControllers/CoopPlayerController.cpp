// Fill out your copyright notice in the Description page of Project Settings.


#include "CoopPlayerController.h"
#include "Engine/Engine.h"
#include "CoopGame/Widgets/DigitDisplayWidget.h"
#include "../CoopGameState.h"
#include "CoopGame/Characters/CharacterParentClass.h"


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



void ACoopPlayerController::Multicast_ShowDebugMessage_Implementation(const FString& Message)
{
	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Red, Message);
	}
}

void ACoopPlayerController::HandleLeft(const FInputActionValue& Value)
{
	if (ActiveUIWidget && ActiveUIWidget->IsInViewport())
	{
		ActiveUIWidget->OnLeftKeyPressed();
	}
}

void ACoopPlayerController::HandleRight(const FInputActionValue& Value)
{
	if (ActiveUIWidget && ActiveUIWidget->IsInViewport())
	{
		ActiveUIWidget->OnRightKeyPressed();
	}
}

void ACoopPlayerController::HandleCloseWidget(const FInputActionValue& Value)
{
	UE_LOG(LogTemp, Warning, TEXT("HandleCloseWidget"));
	ULocalPlayer* LocalPlayer = GetLocalPlayer();
	if (ActiveUIWidget && ActiveUIWidget->IsInViewport())
	{
		ActiveUIWidget->RemoveFromParent();
		ActiveUIWidget = nullptr;
		UEnhancedInputLocalPlayerSubsystem* Subsystem = LocalPlayer->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>();
		if (!Subsystem)return;
		if (ACharacterParentClass* CharacterClass = Cast<ACharacterParentClass>(GetPawn()); CharacterClass && CharacterClass->IMC_UI)
		{
			Subsystem->RemoveMappingContext(CharacterClass->IMC_UI);
		}
	}
}
