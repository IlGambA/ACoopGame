// Fill out your copyright notice in the Description page of Project Settings.

#include "HackerSoundDisplay.h"

#include "NavigationSystemTypes.h"
#include "Blueprint/WidgetTree.h"
#include "Components/Border.h"
#include "Components/HorizontalBoxSlot.h"


void UHackerSoundDisplay::NativeConstruct()
{
	Super::NativeConstruct();
}

void UHackerSoundDisplay::SetNotes(const TArray<int32>& NoteSequence, const TArray<int32>& Secret)
{

	CreateNotes(Secret.Num());
	
	for (int i = 0; i < NoteSequence.Num(); i++)
	{
		NoteBoxes[i]->SetText(FText::AsNumber(NoteSequence[i]));
	}
}

void UHackerSoundDisplay::CreateNotes(int Size)
{
	NoteSequenceContainer->ClearChildren();
	NoteBorders.Reset();
	NoteBoxes.Reset();
	
	for (int i = 0; i < Size; i++)
	{
		UBorder* Border = WidgetTree->ConstructWidget<UBorder>(UBorder::StaticClass());
		UTextBlock* TextBox = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass());
			
		TextBox->SetText(FText::FromString("N"));
		TextBox->SetColorAndOpacity(FSlateColor(FLinearColor::White));
		TextBox->SetJustification(ETextJustify::Center);
		TextBox->SetFont(FSlateFontInfo(FPaths::EngineContentDir() / TEXT("Slate/Fonts/Roboto-Bold.ttf"), 64));
			
		Border->SetBrushColor(FLinearColor::Black);
		Border->SetHorizontalAlignment(HAlign_Center);
		Border->SetVerticalAlignment(VAlign_Center);
		Border->SetContent(TextBox);
			
		UHorizontalBoxSlot* BoxSlot = NoteSequenceContainer->AddChildToHorizontalBox(Border);
		BoxSlot->SetSize(FSlateChildSize(ESlateSizeRule::Fill));

		NoteBorders.Add(Border);
		NoteBoxes.Add(TextBox);
	}
}


