// Fill out your copyright notice in the Description page of Project Settings.

#include "HackerPianoWidget.h"

#include "NavigationSystemTypes.h"
#include "Blueprint/WidgetTree.h"
#include "Components/Border.h"
#include "Components/HorizontalBoxSlot.h"
#include "CoopGame/SoundPuzzle/SoundDataAsset.h"

void UHackerPianoWidget::NativeConstruct()
{
	Super::NativeConstruct();
}

void UHackerPianoWidget::SetNotes(const TArray<int8>& NoteSequence)
{
	CreateNotes(NoteSequence.Num());
    
	for (int i = 0; i < NoteSequence.Num(); i++)
	{
		Notes NoteEnum = static_cast<Notes>(NoteSequence[i]);

		if (IsValid(NoteTexture))
		{
			NoteBoxes[i]->SetBrushFromTexture(NoteTexture);
			NoteBoxes[i]->SetDesiredSizeOverride(FVector2D(64.f, 64.f));

			if (UHorizontalBoxSlot* HSlot = Cast<UHorizontalBoxSlot>(NoteBorders[i]->Slot))
			{
				HSlot->SetVerticalAlignment(VAlign_Center);
				// Example: place notes at different vertical positions
				float VerticalOffset = ((NoteSequence[i] - 6) * 42.5f);
				FMargin NewPadding(0.f, VerticalOffset, 0.f, 0.f);
				HSlot->SetPadding(NewPadding);

				HSlot->SetVerticalAlignment(VAlign_Top);
			}
		}
		else
		{
			UE_LOG(LogTemp, Error, TEXT("NoteTexture is NULL"));
		}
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
		UImage* NoteImage = WidgetTree->ConstructWidget<UImage>(UImage::StaticClass());
		
		NoteImage->SetBrushFromTexture(nullptr); 
		//NoteImage->SetBrushTintColor(FColor::Black);
		NoteImage->SetDesiredSizeOverride(FVector2D(512.f, 512.f));

		Border->SetDesiredSizeScale(FVector2D(512.f, 512.f));
		Border->SetBrushColor(FLinearColor::Transparent);
		Border->SetHorizontalAlignment(HAlign_Center);
		Border->SetVerticalAlignment(VAlign_Center);
		Border->SetContent(NoteImage);

		UHorizontalBoxSlot* BoxSlot = NoteSequenceContainer->AddChildToHorizontalBox(Border);
		BoxSlot->SetSize(FSlateChildSize(ESlateSizeRule::Fill));

		NoteBorders.Add(Border);
		NoteBoxes.Add(NoteImage);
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

	for (UImage* NoteBox : NoteBoxes)
	{
		NoteBox->SetRenderOpacity(FMath::Clamp(Alpha, 0.0f, 1.0f));
	}

	if (FadeElapsed >= FadeDuration)
	{
		for (UImage*  NoteBox : NoteBoxes)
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


