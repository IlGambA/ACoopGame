// Fill out your copyright notice in the Description page of Project Settings.

#include "GameplayGameMode.h"
#include "GameFramework/PlayerStart.h"
#include "EngineUtils.h"
#include "CoopGame/Core/CoopPlayerState.h"
#include "CoopGame/Core/CoopGameState.h"
#include "CoopGame/Characters/CharacterDefinition.h"
#include "../Puzzle/KeycodePuzzle.h"
#include "CoopGame/Core/CoopPlayerController.h"
#include "Kismet/GameplayStatics.h"


AGameplayGameMode::AGameplayGameMode()
{
	bUseSeamlessTravel = true;
	CodePuzzleRef = new KeycodePuzzle;
}

void AGameplayGameMode::BeginPlay()
{
	Super::BeginPlay();
	ACoopGameState* GameStateRef = Cast<ACoopGameState>(GetWorld()->GetGameState());
	if (CodePuzzleRef && GameStateRef)
	{
		GameStateRef->PuzzleSolution =  CodePuzzleRef->CodeGeneration();
		CodePuzzleRef->DebugShowCode();
	}
	
}


UClass* AGameplayGameMode::GetDefaultPawnClassForController_Implementation(AController* InController)
{
	UE_LOG( LogGameMode, Log, TEXT("GetDefaultPawnClassForController: Called for controller %s."), *InController->GetName());
	if (ACoopPlayerState* PlayerState = InController->GetPlayerState<ACoopPlayerState>())
	{
		// Prova a ripristinare la selezione del personaggio se non � presente
		if (!PlayerState->GetCurrentSelectedCharacter())
		{
			if (ACoopGameState* CoopGS = GetGameState<ACoopGameState>())
			{
				CoopGS->RestorePlayerCharacterSelection(PlayerState);
			}
		}

		UClass* PickedClass = PlayerState->GetPickedCharacterClass();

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
	UE_LOG( LogGameMode, Log, TEXT("FindPlayerStart: Called for player %s with incoming name '%s'."), *Player->GetName(), *IncomingName);
	ACoopPlayerState* CoopPS = Player ? Player->GetPlayerState<ACoopPlayerState>() : nullptr;
	if (!CoopPS)
	{
		UE_LOG(LogGameMode, Warning, TEXT("FindPlayerStart: Cannot find CoopPlayerState for %s. Falling back to default spawn."), *Player->GetName());
		return Super::FindPlayerStart_Implementation(Player, IncomingName);
	}

	// Prova a ripristinare la selezione del personaggio se non � presente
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

APlayerController* AGameplayGameMode::SpawnPlayerControllerCommon(ENetRole InRemoteRole, FVector const& SpawnLocation,FRotator const& SpawnRotation, TSubclassOf<APlayerController> InPlayerControllerClass)
{
	UE_LOG( LogGameMode, Log, TEXT("SpawnPlayerController: Spawning player controller COMMON %s: "),  *Cast<ACoopPlayerState>(UGameplayStatics::GetPlayerState(GetWorld(), 0))->GetCurrentSelectedCharacter()->CharacterName.ToString());
	
	return Super::SpawnPlayerControllerCommon(InRemoteRole, SpawnLocation, SpawnRotation, InPlayerControllerClass);
}

APlayerController* AGameplayGameMode::Login(UPlayer* NewPlayer, ENetRole InRemoteRole,const FString& Portal, const FString& Options,const FUniqueNetIdRepl& UniqueId, FString& ErrorMessage)
{
	UE_LOG( LogGameMode, Log, TEXT("LOGIN : Spawning player controller with options '%s'."), *Options);
	UClass* ControllerToSpawn = PlayerControllerClass;

	FString CharacterName;
	FParse::Value(*Options, TEXT("Character="), CharacterName);

	if (CharacterName.Equals(TEXT("Hacker"), ESearchCase::IgnoreCase))
	{
		//ControllerToSpawn = ACoopBrainPlayerController::StaticClass();
	}
	else if (CharacterName.Equals(TEXT("Agent"), ESearchCase::IgnoreCase))
	{
		//ControllerToSpawn = ACoopMusclePlayerController::StaticClass();
	}

	PlayerControllerClass = ACoopPlayerController::StaticClass();

	return Super::Login(NewPlayer, InRemoteRole, Portal, Options, UniqueId, ErrorMessage);
}


AGameplayGameMode::~AGameplayGameMode()
{
	delete CodePuzzleRef;
	CodePuzzleRef = nullptr;
}
