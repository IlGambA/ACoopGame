// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"

/**
 * 
 */
class COOPGAME_API KeycodePuzzle
{
public:
	KeycodePuzzle();
	~KeycodePuzzle();

	TArray<int8> CodeGeneration();
	void DebugShowCode();
	TArray<int8> PuzzleCodeSolution;

	template <typename T>
	bool CheckEquals(const TArray<T>& input, const TArray<T>& solution)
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

private:
	int8 SolutionMaxNumbers = 4;

};
