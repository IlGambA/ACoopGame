// Fill out your copyright notice in the Description page of Project Settings.


#include "Piano.h"
#include "CoopGame/Core/Puzzle/SoundPlatform.h"
#include "CoopGame/Core/Puzzle/Utils.h"

// Sets default values
APiano::APiano()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;
}

// Called when the game starts or when spawned
void APiano::BeginPlay()
{
	Super::BeginPlay();
	PuzzleSolution = { Notes::DO_1, Notes::RE_1,Notes::MI_1,Notes::FA_1 }; //Hardcoded at the moment
}


void APiano::AddNote(Notes NoteID)
{
		NoteArray.Add(NoteID);

		if (NoteArray.Num() > PuzzleSolution.Num())
		{
			NoteArray.RemoveAt(0);
		}

		ResetStartTimer();

		for (int32 i = 0; i < NoteArray.Num(); ++i)
		{
			UE_LOG(LogTemp, Warning, TEXT("Array (%d) : %d"), i, static_cast<int32>(NoteArray[i])); //Debug Purpose
		}

		if (Utils::CheckEquals(NoteArray, PuzzleSolution))
		{
			UE_LOG(LogTemp, Warning, TEXT("Correct combination")) //Debug Purpose
			b_IsPuzzleSolved = true;
			GetWorld()->GetTimerManager().ClearTimer(TimerHandler); //Deleting timer to avoid array erasing
		}
	
	
}


TArray<int8> APiano::GetPuzzleSolution()
{
	auto Solution = Utils::ConvertArrayToInt8(PuzzleSolution);
	return Solution;
}

void APiano::OnTimerFinished()
{
	NoteArray.Empty();
	UE_LOG(LogTemp, Warning, TEXT("Clear Array")) //Debug purpose
}
void APiano::ResetStartTimer()
{
	GetWorld()->GetTimerManager().ClearTimer(TimerHandler);
	GetWorld()->GetTimerManager().SetTimer(TimerHandler, this, &APiano::OnTimerFinished, Timer, false);
}
