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
		GameStateRef->CodePuzzleSolution =  CodePuzzleRef->CodeGeneration();
		CodePuzzleRef->DebugShowCode();
	}
	if (GameStateRef)
	{
		GameStateRef->GameTimer = GameDuration; 
		StartCountdown(GameStateRef->GameTimer);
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
			#ifdef UE_BUILD_DEVELOPMENT
			// Development only purpose. A level is selected by bypassing the lobby level
			if (Cast<AHackerPlayerController>(InController))
			{
				return HackerCharacterDefinition->CharacterClass;
			}
			else if (Cast<AAgentPlayerController>(InController))
			{
				return AgentCharacterDefinition->CharacterClass;
			}
			#endif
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
		// Development only purpose. A level is selected by bypassing the lobby level
		#ifdef UE_BUILD_DEVELOPMENT
		ACoopGameState* GameStateRef = GetGameState<ACoopGameState>();
		if (AHackerPlayerController* HackerPC = Cast<AHackerPlayerController>(Player))
		{
			PickedDefinition = HackerCharacterDefinition;
			CoopPS->SetCurrentSelectedCharacter(HackerCharacterDefinition);
			GameStateRef->HackerPlayerController = HackerPC;
		}
		else if (AAgentPlayerController* AgentPC = Cast<AAgentPlayerController>(Player))
		{
			PickedDefinition = AgentCharacterDefinition;
			CoopPS->SetCurrentSelectedCharacter(AgentCharacterDefinition);
			GameStateRef->AgentPlayerController = AgentPC;
		}
		#endif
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

TSubclassOf<APlayerController> AGameplayGameMode::GetPlayerControllerClassToSpawnForSeamlessTravel(APlayerController* PreviousPlayerController)
{
	if (PreviousPlayerController)
	{
		if (ACoopPlayerState* CoopPS = PreviousPlayerController->GetPlayerState<ACoopPlayerState>())
		{
			FString CharacterName = CoopPS->GetCurrentSelectedCharacter()->CharacterName.ToString();
			UE_LOG(LogGameMode, Log, TEXT("GetPlayerControllerClassToSpawnForSeamlessTravel for character: %s"), *CharacterName);

			if (CharacterName.Equals("Hacker"))
			{
				return AHackerPlayerController::StaticClass();
			}
			if (CharacterName.Equals("Agent"))
			{
				return AAgentPlayerController::StaticClass();
			}
		}
	}
	return ACoopPlayerController::StaticClass();
}

void AGameplayGameMode::HandleSeamlessTravelPlayer(AController*& C)
{
	Super::HandleSeamlessTravelPlayer(C);
	
	ACoopGameState* GameStateRef = GetGameState<ACoopGameState>();
	if (!C || !GameStateRef)
	{
		return;
	}
	
	if (AHackerPlayerController* HackerPC = Cast<AHackerPlayerController>(C))
	{
		UE_LOG(LogGameMode, Log, TEXT("Seamless travel: Assigning HackerPlayerController to GameState."));
		GameStateRef->HackerPlayerController = HackerPC;
	}
	else if (AAgentPlayerController* AgentPC = Cast<AAgentPlayerController>(C))
	{
		UE_LOG(LogGameMode, Log, TEXT("Seamless travel: Assigning AgentPlayerController to GameState."));
		GameStateRef->AgentPlayerController = AgentPC;
	}
}


APlayerController* AGameplayGameMode::SpawnPlayerController(ENetRole InRemoteRole, const FString& Options)
{
	// Development only purpose. A level is selected by bypassing the lobby level
	#ifdef UE_BUILD_DEVELOPMENT
	TSubclassOf<APlayerController> ControllerClass = ACoopPlayerController::StaticClass();
	
	if (static_cast<int32>(InRemoteRole) == 1)
	{
		ControllerClass = AHackerPlayerController::StaticClass();
	}
	else if (static_cast<int32>(InRemoteRole) == 2)
	{
		ControllerClass = AAgentPlayerController::StaticClass();
	}

	FActorSpawnParameters SpawnParams;
	SpawnParams.ObjectFlags |= RF_Transient;
	SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
	
	APlayerController* NewPC = GetWorld()->SpawnActor<APlayerController>(ControllerClass, SpawnParams);
	return NewPC;
	#endif
	return Super::SpawnPlayerController(InRemoteRole, Options);
}


void AGameplayGameMode::StartCountdown(int32 Duration)
{
	if (ACoopGameState* GameStateRef = GetGameState<ACoopGameState>())
	{
		// Tick every second
		GameStateRef->GameTimer = Duration;
		GetWorldTimerManager().SetTimer(CountdownTimerHandle,this,&AGameplayGameMode::TickCountdown,1.0f,true);
	}
}

void AGameplayGameMode::TickCountdown()
{
	ACoopGameState* GameStateRef = Cast<ACoopGameState>(GetWorld()->GetGameState());
	if (GameStateRef && GameStateRef->GameTimer > 0)
	{
		GameStateRef->GameTimer--;
		// uncomment to print remaining timer on screen
		//GEngine->AddOnScreenDebugMessage(-1, 15.f, FColor::Cyan, FString::Printf(TEXT("GameTime: %d"), GameStateRef->GameTimer));
		if (GameStateRef->GameTimer <= 0)
		{
			GetWorldTimerManager().ClearTimer(CountdownTimerHandle);
			GEngine->AddOnScreenDebugMessage(-1, 15.f, FColor::Cyan, TEXT("Finish Countdown Timer"));
		}
	}
}


AGameplayGameMode::~AGameplayGameMode()
{
	delete CodePuzzleRef;
	CodePuzzleRef = nullptr;
}
