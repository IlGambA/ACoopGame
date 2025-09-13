// Fill out your copyright notice in the Description page of Project Settings.


#include "KeycodePuzzle.h"

KeycodePuzzle::KeycodePuzzle()
{
}

KeycodePuzzle::~KeycodePuzzle()
{
}
TArray<int8> KeycodePuzzle::CodeGeneration()
{
	for (int i = 0; i < SolutionMaxNumbers; ++i)
	{
		PuzzleCodeSolution.Add(FMath::RandRange(0, 9));
	}
	return PuzzleCodeSolution;
}

void KeycodePuzzle::DebugShowCode()
{
	FString message = "puzzle code solution: ";
	if (GEngine)
	{
		for (int i = 0; i < PuzzleCodeSolution.Num(); ++i)
		{
			message += FString::Printf(TEXT("%d"), PuzzleCodeSolution[i]);
		}
		GEngine->AddOnScreenDebugMessage(-1, 15.f, FColor::Cyan, message);
	}
}
