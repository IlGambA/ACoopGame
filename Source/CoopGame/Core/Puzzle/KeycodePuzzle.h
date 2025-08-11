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

	TArray<int32> CodeGeneration();
	void DebugShowCode();
	bool CheckSolution(const TArray<int32>& , const TArray<int32>& array);
	TArray<int32> PuzzleCodeSolution;

private:
	int32 SolutionMaxNumbers = 4;

};
