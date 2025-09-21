// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "GameplayGameMode.generated.h"

/**
 * 
 */

class KeycodePuzzle;
UCLASS()

class COOPGAME_API AGameplayGameMode : public AGameModeBase
{
	GENERATED_BODY()
public:
	AGameplayGameMode();
	void TickCountdown();
protected:

	virtual UClass* GetDefaultPawnClassForController_Implementation(AController* InController) override;

	virtual AActor* FindPlayerStart_Implementation(AController* Player, const FString& IncomingName = TEXT("")) override;

	virtual TSubclassOf<APlayerController> GetPlayerControllerClassToSpawnForSeamlessTravel(APlayerController* PreviousPlayerController) override;

	virtual void HandleSeamlessTravelPlayer(AController*& C) override;

	virtual APlayerController* SpawnPlayerController(ENetRole InRemoteRole, const FString& Options) override;

	UPROPERTY(EditDefaultsOnly, Category = "Player Controller")
	TSubclassOf<APlayerController> HackerPlayerController;
	UPROPERTY(EditDefaultsOnly, Category = "Player Controller")
	TSubclassOf<APlayerController> AgentPlayerController;
	
	void StartCountdown(int32 Duration);
	virtual void BeginPlay() override;

	UPROPERTY(EditDefaultsOnly, Category = "Game Time", meta = (DisplayName = "Countdown"))
	int32 GameDuration = 60 * 5; // 5 minutes

	UPROPERTY(EditDefaultsOnly, Category = "Character Spawns", meta = (DisplayName = "Hacker Data Asset"))
	class UCharacterDefinition* HackerCharacterDefinition;

	UPROPERTY(EditDefaultsOnly, Category = "Character Spawns", meta = (DisplayName = "Agent Data Asset"))
	class UCharacterDefinition* AgentCharacterDefinition;


private:
	FTimerHandle CountdownTimerHandle;

};
