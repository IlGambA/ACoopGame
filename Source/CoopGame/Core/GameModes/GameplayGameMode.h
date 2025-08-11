// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "GameplayGameMode.generated.h"

/**
 * 
 */

class KeycodePuzzle;


UENUM(BlueprintType)
enum class EPuzzleType : uint8
{
	None        UMETA(DisplayName="None"),
	RoomTemperatureIQ UMETA(DisplayName="RoomTemperatureIQ Puzzle"),
	LaserRun UMETA(DisplayName="LaserRun Puzzle"),
	SafePath  UMETA(DisplayName="SafePath Puzzle")
};

UCLASS()

class COOPGAME_API AGameplayGameMode : public AGameModeBase
{
	GENERATED_BODY()
public:
	AGameplayGameMode();
	virtual ~AGameplayGameMode();

	KeycodePuzzle* CodePuzzleRef;

protected:

	virtual UClass* GetDefaultPawnClassForController_Implementation(AController* InController) override;

	virtual AActor* FindPlayerStart_Implementation(AController* Player, const FString& IncomingName = TEXT("")) override;

	virtual void BeginPlay() override;

	UPROPERTY(EditDefaultsOnly, Category = "Character Spawns", meta = (DisplayName = "Hacker Data Asset"))
	class UCharacterDefinition* HackerCharacterDefinition;

	UPROPERTY(EditDefaultsOnly, Category = "Character Spawns", meta = (DisplayName = "Agent Data Asset"))
	class UCharacterDefinition* AgentCharacterDefinition;


private:
};
