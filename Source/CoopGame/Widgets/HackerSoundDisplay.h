// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "Blueprint/WidgetTree.h"
#include "CoopGame/Core/CoopGameState.h"
#include "CoreMinimal.h"
#include "GameWidgetParentClass.h"
#include "Components/Border.h"
#include "Components/HorizontalBox.h"
#include "Components/TextBlock.h"
#include "HackerSoundDisplay.generated.h"

/**
 * 
 */
UCLASS()
class COOPGAME_API UHackerSoundDisplay : public UGameWidgetParentClass
{
protected:
	virtual void NativeConstruct() override;
	
	GENERATED_BODY()

	UPROPERTY()
	TArray<UBorder*> NoteBorders;
	UPROPERTY()
	TArray<UTextBlock*> NoteBoxes;

	UPROPERTY(meta = (BindWidget))
	UHorizontalBox* NoteSequenceContainer;

public:
	UFUNCTION()
	void SetNotes(const TArray<int32>& NoteSequence, const TArray<int32>& Secret);
	UFUNCTION()
	void CreateNotes(int Size);
};
