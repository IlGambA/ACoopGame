// Fill out your copyright notice in the Description page of Project Settings.


#include "Piano.h"
#include "CoopGame/Core/Puzzle/SoundPlatform.h"
#include "CoopGame/Core/Puzzle/KeycodePuzzle.h"

// Sets default values
APiano::APiano()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;
	UtilsRef = new KeycodePuzzle;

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
	for (Notes i : NoteArray)
	{
		UE_LOG(LogTemp, Warning, TEXT("Array (%d) : %d"), i , static_cast<int32>(i));
	}
	if (UtilsRef->CheckEquals(NoteArray, PuzzleSolution))
	{
		UE_LOG(LogTemp, Warning, TEXT("Combinazione giusta"))

	}
}

APiano::~APiano()
{
	delete UtilsRef;
	UtilsRef = nullptr;
}
