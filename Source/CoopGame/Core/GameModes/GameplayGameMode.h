// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "GameplayGameMode.generated.h"

/**
 * 
 */
UCLASS()
class COOPGAME_API AGameplayGameMode : public AGameModeBase
{
	GENERATED_BODY()
public:
	AGameplayGameMode();
protected:

	virtual UClass* GetDefaultPawnClassForController_Implementation(AController* InController) override;

	virtual AActor* FindPlayerStart_Implementation(AController* Player, const FString& IncomingName = TEXT("")) override;

	UPROPERTY(EditDefaultsOnly, Category = "Character Spawns", meta = (DisplayName = "Hacker Data Asset"))
	class UCharacterDefinition* HackerCharacterDefinition;

	UPROPERTY(EditDefaultsOnly, Category = "Character Spawns", meta = (DisplayName = "Agent Data Asset"))
	class UCharacterDefinition* AgentCharacterDefinition;
};
