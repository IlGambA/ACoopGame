// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CoopGame/FirstPuzzle/MovingDoor.h"
#include "LevelTransitionDoor.generated.h"

class ALevelStreamingManager;

/**
 * 
 */
UCLASS()
class COOPGAME_API ALevelTransitionDoor : public AMovingDoor
{
	GENERATED_BODY()

public:
	UPROPERTY(EditInstanceOnly, Category="Level Streaming")
	TSoftObjectPtr<UWorld> LevelToLoad;

	UPROPERTY(EditInstanceOnly, Category="Level Streaming")
	TSoftObjectPtr<UWorld> LevelToUnload;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Level Streaming")
	TSubclassOf<ALevelStreamingManager> RenderTargetPoolManager = nullptr;
	
};
