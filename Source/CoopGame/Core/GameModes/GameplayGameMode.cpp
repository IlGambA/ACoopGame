// Fill out your copyright notice in the Description page of Project Settings.

#include "GameplayGameMode.h"
#include "GameFramework/PlayerStart.h"
#include "EngineUtils.h"
#include "CoopGame/Core/CoopPlayerState.h"
#include "CoopGame/Core/CoopGameState.h"
#include "CoopGame/Characters/CharacterDefinition.h"
#include "../Puzzle/KeycodePuzzle.h"
#include "CoopGame/Characters/Agent/AgentCharacter.h"
#include "CoopGame/Core/PlayerControllers/AgentPlayerController.h"
#include "CoopGame/Core/PlayerControllers/CoopPlayerController.h"
#include "CoopGame/Core/PlayerControllers/HackerPlayerController.h"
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

TSubclassOf<APlayerController> AGameplayGameMode::GetPlayerControllerClassToSpawnForSeamlessTravel(APlayerController* PreviousPC)
{
	UE_LOG( LogGameMode, Log, TEXT("SpawnPlayerController: Spawning player controller COMMON %s: "),  *Cast<ACoopPlayerState>(UGameplayStatics::GetPlayerState(GetWorld(), 0))->GetCurrentSelectedCharacter()->CharacterName.ToString());
	
	UClass* PCClassToSpawn;
	
	if (Cast<ACoopPlayerState>(UGameplayStatics::GetPlayerState(GetWorld(), 0))->GetCurrentSelectedCharacter()->CharacterName.ToString().Equals("Hacker"))
	{
		PCClassToSpawn = AHackerPlayerController::StaticClass();
	}
	else if (Cast<ACoopPlayerState>(UGameplayStatics::GetPlayerState(GetWorld(), 0))->GetCurrentSelectedCharacter()->CharacterName.ToString().Equals("Agent"))
	{
		PCClassToSpawn = AAgentPlayerController::StaticClass();
	}
	else
	{
		PCClassToSpawn = ACoopPlayerController::StaticClass();
	}

	return PCClassToSpawn;
}

// void AGameplayGameMode::HandleSeamlessTravelPlayer(AController*& C)
// {
//
// 	UE_LOG( LogGameMode, Log, TEXT("SpawnPlayerController: Spawning player controller COMMON %s: "),  *Cast<ACoopPlayerState>(UGameplayStatics::GetPlayerState(GetWorld(), 0))->GetCurrentSelectedCharacter()->CharacterName.ToString());
// 	UE_LOG( LogGameMode, Log, TEXT("SpawnPlayerController: Spawning player controller CONTROLLERR %s: "),  *C->GetName());

	// ACoopPlayerController *newPlayerController;
	//
	// if (Cast<ACoopPlayerState>(UGameplayStatics::GetPlayerState(GetWorld(), 0))->GetCurrentSelectedCharacter()->CharacterName.ToString().Equals("Hacker"))
	// {
	// 	newPlayerController = AHackerPlayerController::StaticClass();
	// }
	// else if (Cast<ACoopPlayerState>(UGameplayStatics::GetPlayerState(GetWorld(), 0))->GetCurrentSelectedCharacter()->CharacterName.ToString().Equals("Agent"))
	// {
	// 	newPlayerController = AAgentPlayerController::StaticClass();
	// }
	
	//Super::HandleSeamlessTravelPlayer(C);
//}

// APlayerController* AGameplayGameMode::SpawnPlayerControllerCommon(ENetRole InRemoteRole, FVector const& SpawnLocation,FRotator const& SpawnRotation, TSubclassOf<APlayerController> InPlayerControllerClass)
// {
// 	UE_LOG( LogGameMode, Log, TEXT("SpawnPlayerController: Spawning player controller COMMON %s: "),  *Cast<ACoopPlayerState>(UGameplayStatics::GetPlayerState(GetWorld(), 0))->GetCurrentSelectedCharacter()->CharacterName.ToString());
//
// 	ACoopPlayerController *newPlayerController;
// 	FActorSpawnParameters SpawnInfo;
// 	SpawnInfo.Instigator = GetInstigator();
// 	SpawnInfo.ObjectFlags |= RF_Transient;
// 	SpawnInfo.bDeferConstruction = true;
// 	if (Cast<ACoopPlayerState>(UGameplayStatics::GetPlayerState(GetWorld(), 0))->GetCurrentSelectedCharacter()->CharacterName.ToString().Equals("Hacker"))
// 	{
// 		newPlayerController = AHackerPlayerController::StaticClass();
// 	}
// 	else if (Cast<ACoopPlayerState>(UGameplayStatics::GetPlayerState(GetWorld(), 0))->GetCurrentSelectedCharacter()->CharacterName.ToString().Equals("Agent"))
// 	{
// 		newPlayerController = AAgentPlayerController::StaticClass();
// 	}
// 	else
// 	{
// 		newPlayerController = ACoopPlayerController::StaticClass();
// 	}
// 	if (newPlayerController)
// 	{
// 		if (InRemoteRole == ROLE_SimulatedProxy)
// 		{
// 			newPlayerController->SetAsLocalPlayerController();
// 		}
// 		UGameplayStatics::FinishSpawningActor(newPlayerController, FTransform(SpawnRotation, SpawnLocation));
// 	}
// 	return newPlayerController;
// }

AGameplayGameMode::~AGameplayGameMode()
{
	delete CodePuzzleRef;
	CodePuzzleRef = nullptr;
}
