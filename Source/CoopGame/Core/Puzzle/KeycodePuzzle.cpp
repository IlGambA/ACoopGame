// Fill out your copyright notice in the Description page of Project Settings.


#include "KeycodePuzzle.h"

KeycodePuzzle::KeycodePuzzle()
{
}

KeycodePuzzle::~KeycodePuzzle()
{
}
void KeycodePuzzle::codeGeneration()
{
	for (int i = 0; i < solutionMaxNumbers; ++i)
	{
		puzzleCodeSolution.Add(FMath::RandRange(0, 9));
	}
}

void KeycodePuzzle::debugShowCode()
{
	if (GEngine)
	{
		for (int i = 0; i < puzzleCodeSolution.Num(); ++i)
		{
			const FString message = FString::Printf(TEXT("Digit number %d is: %d"), i, puzzleCodeSolution[i]);
			GEngine->AddOnScreenDebugMessage(-1, 15.f, FColor::Cyan, message);
		}

	}
}
bool KeycodePuzzle::checkSolution(const TArray<int32>& input , const TArray<int32>& solution)
{
	if (input.Num() != solution.Num())
	{
		return false;
	}

	for (int i = 0; i < input.Num(); ++i)
	{
		if (input[i] != solution[i])
		{
			return false;
		}
	}
	return true;
}
