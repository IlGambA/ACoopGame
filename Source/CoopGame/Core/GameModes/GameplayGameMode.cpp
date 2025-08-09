// Fill out your copyright notice in the Description page of Project Settings.

#include "GameplayGameMode.h"
#include "GameFramework/PlayerStart.h"
#include "EngineUtils.h"
#include "CoopGame/Core/CoopPlayerState.h"
#include "CoopGame/Core/CoopGameState.h"
#include "CoopGame/Characters/CharacterDefinition.h"

AGameplayGameMode::AGameplayGameMode()
{
	bUseSeamlessTravel = true;
	solutionMaxNumbers = 4;
}

void AGameplayGameMode::BeginPlay()
{
	Super::BeginPlay();

	codeGeneration();
	debugShowCode();
}

void AGameplayGameMode::codeGeneration()
{
	for (int i = 0; i < solutionMaxNumbers; ++i)
	{
		puzzleCodeSolution.Add(FMath::RandRange(0, 9));
	}
}

void AGameplayGameMode::debugShowCode()
{
	if (GEngine)
	{
		for (int i = 0; i < puzzleCodeSolution.Num(); ++i)
		{
			const FString message = FString::Printf(TEXT("Digit number %d is: %d"), i, puzzleCodeSolution[i]);
			GEngine->AddOnScreenDebugMessage(-1, 15.f, FColor::Cyan, message);
		}
	}
}

UClass* AGameplayGameMode::GetDefaultPawnClassForController_Implementation(AController* InController)
{
	if (ACoopPlayerState* playerState = InController->GetPlayerState<ACoopPlayerState>())
	{
		// Prova a ripristinare la selezione del personaggio se non è presente
		if (!playerState->GetCurrentSelectedCharacter())
		{
			if (ACoopGameState* CoopGS = GetGameState<ACoopGameState>())
			{
				CoopGS->RestorePlayerCharacterSelection(playerState);
			}
		}

		UClass* PickedClass = playerState->GetPickedCharacterClass();

		if (PickedClass)
		{
			UE_LOG(LogGameMode, Log, TEXT("GetDefaultPawnClassForController: Using picked class '%s' for player %s"),
				*PickedClass->GetName(), *InController->GetName());
			return PickedClass;
		}
		else
		{
			UE_LOG(LogGameMode, Warning, TEXT("GetDefaultPawnClassForController: No picked class for player %s, using default"),
				*InController->GetName());
		}
	}

	return Super::GetDefaultPawnClassForController_Implementation(InController);
}

AActor* AGameplayGameMode::FindPlayerStart_Implementation(AController* Player, const FString& IncomingName)
{
	ACoopPlayerState* CoopPS = Player ? Player->GetPlayerState<ACoopPlayerState>() : nullptr;
	if (!CoopPS)
	{
		UE_LOG(LogGameMode, Warning, TEXT("FindPlayerStart: Cannot find CoopPlayerState for %s. Falling back to default spawn."), *Player->GetName());
		return Super::FindPlayerStart_Implementation(Player, IncomingName);
	}

	// Prova a ripristinare la selezione del personaggio se non è presente
	if (!CoopPS->GetCurrentSelectedCharacter())
	{
		if (ACoopGameState* CoopGS = GetGameState<ACoopGameState>())
		{
			CoopGS->RestorePlayerCharacterSelection(CoopPS);
		}
	}

	UCharacterDefinition* PickedDefinition = CoopPS->GetPickedCharacterDefinition();
	if (!PickedDefinition)
	{
		UE_LOG(LogGameMode, Warning, TEXT("FindPlayerStart: PlayerState for %s has no picked character definition. Falling back to default spawn."), *Player->GetName());
		return Super::FindPlayerStart_Implementation(Player, IncomingName);
	}

	FName TargetTag;
	if (PickedDefinition == HackerCharacterDefinition)
	{
		TargetTag = FName("HackerSpawn");
	}
	else if (PickedDefinition == AgentCharacterDefinition)
	{
		TargetTag = FName("AgentSpawn");
	}
	else
	{
		UE_LOG(LogGameMode, Warning, TEXT("FindPlayerStart: Picked definition '%s' does not have a designated spawn point. Falling back to default spawn."), *PickedDefinition->GetName());
		return Super::FindPlayerStart_Implementation(Player, IncomingName);
	}

	UWorld* World = GetWorld();
	if (World)
	{
		for (TActorIterator<APlayerStart> It(World); It; ++It)
		{
			APlayerStart* StartPoint = *It;
			if (StartPoint && StartPoint->PlayerStartTag == TargetTag)
			{
				UE_LOG(LogGameMode, Log, TEXT("Found spawn point with tag '%s' for player %s."), *TargetTag.ToString(), *Player->GetName());
				return StartPoint;
			}
		}
	}

	UE_LOG(LogGameMode, Error, TEXT("FindPlayerStart: Could not find a PlayerStart with tag '%s' in the level! Check your map setup."), *TargetTag.ToString());
	return Super::FindPlayerStart_Implementation(Player, IncomingName);
}