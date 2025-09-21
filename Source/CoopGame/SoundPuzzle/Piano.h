// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "SoundDataAsset.h"
#include "Net/UnrealNetwork.h"
#include "Piano.generated.h"

class Utils;
class UMelodiesDataTable;
UCLASS()
class COOPGAME_API APiano : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	APiano();
protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
public:	
	void AddNote(Notes);

	TArray<Notes> NoteArray;

	UPROPERTY(EditAnywhere)
	float Timer;
	bool b_IsPuzzleSolved = false;

private:
	TArray <Notes> PuzzleSolution;
	FTimerHandle TimerHandler;
	UPROPERTY(EditDefaultsOnly)
	UDataTable* MelodiesTable;
	
	void OnTimerFinished();
	void ResetStartTimer();
	TArray<Notes> PickRandomMelody();

};
