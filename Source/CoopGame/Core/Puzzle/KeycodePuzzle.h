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

	void codeGeneration();
	void debugShowCode();
	bool checkSolution(const TArray<int>& , const TArray<int>& array);
	TArray<int32> puzzleCodeSolution;

private:
	int32 solutionMaxNumbers = 4;

};
