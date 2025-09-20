// Fill out your copyright notice in the Description page of Project Settings.

#include "HackerPianoWidget.h"

#include "NavigationSystemTypes.h"
#include "Blueprint/WidgetTree.h"
#include "Components/Border.h"
#include "Components/HorizontalBoxSlot.h"


void UHackerPianoWidget::NativeConstruct()
{
	Super::NativeConstruct();
}

void UHackerPianoWidget::SetNotes(const TArray<int8>& NoteSequence, const TArray<int8>& Secret)
{

	CreateNotes(Secret.Num());
	
	for (int i = 0; i < NoteSequence.Num(); i++)
	{
		NoteBoxes[i]->SetText(FText::AsNumber(NoteSequence[i]));
	}
}

void UHackerPianoWidget::CreateNotes(int Size)
{
	NoteSequenceContainer->ClearChildren();
	NoteBorders.Reset();
	NoteBoxes.Reset();
	
	for (int i = 0; i < Size; i++)
	{
		UBorder* Border = WidgetTree->ConstructWidget<UBorder>(UBorder::StaticClass());
		UTextBlock* TextBox = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass());
			
		TextBox->SetText(FText::FromString(""));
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
	FadeOutNotes();
}

void UHackerPianoWidget::FadeOutNotes()
{
	if (NoteBoxes.IsEmpty()) return;
	ResetTimer();
}

void UHackerPianoWidget::UpdateFade()
{

	FadeElapsed += 0.01f;
	float Alpha = 1.0f - (FadeElapsed / FadeDuration);

	for (UTextBlock* NoteBox : NoteBoxes)
	{
		NoteBox->SetRenderOpacity(FMath::Clamp(Alpha, 0.0f, 1.0f));
	}

	if (FadeElapsed >= FadeDuration)
	{
		for (UTextBlock* NoteBox : NoteBoxes)
		{
			NoteBox->SetRenderOpacity(0.0f);
		}
	}
}

void UHackerPianoWidget::ResetTimer()
{
	FadeElapsed = 0.0f;
	GetWorld()->GetTimerManager().ClearTimer(FadeHandle);
	GetWorld()->GetTimerManager().SetTimer(FadeHandle, this, &UHackerPianoWidget::UpdateFade, 0.01f, true);
}


