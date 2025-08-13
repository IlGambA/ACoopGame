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
	virtual ~AGameplayGameMode() override;
	KeycodePuzzle* CodePuzzleRef;
protected:

	virtual UClass* GetDefaultPawnClassForController_Implementation(AController* InController) override;

	virtual AActor* FindPlayerStart_Implementation(AController* Player, const FString& IncomingName = TEXT("")) override;

	virtual TSubclassOf<APlayerController> GetPlayerControllerClassToSpawnForSeamlessTravel(APlayerController* PreviousPlayerController);

	//virtual APlayerController* SpawnPlayerControllerCommon(ENetRole InRemoteRole, FVector const& SpawnLocation, FRotator const& SpawnRotation, TSubclassOf<APlayerController> InPlayerControllerClass) override;
	
	virtual void BeginPlay() override;

	UPROPERTY(EditDefaultsOnly, Category = "Character Spawns", meta = (DisplayName = "Hacker Data Asset"))
	class UCharacterDefinition* HackerCharacterDefinition;

	UPROPERTY(EditDefaultsOnly, Category = "Character Spawns", meta = (DisplayName = "Agent Data Asset"))
	class UCharacterDefinition* AgentCharacterDefinition;


private:
};
