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

		if (IsValid(NoteTexture) && IsValid(FlatNoteTexture))
		{
			if (UHorizontalBoxSlot* HSlot = Cast<UHorizontalBoxSlot>(NoteBorders[i]->Slot))
			{
				FNoteVisualInfo Info = GetNoteVisualInfo(NoteEnum);
				if (Info.bIsFlat)
				{
					NoteBoxes[i]->SetDesiredSizeOverride(FVector2D(128.f, 128.f));
					NoteBoxes[i]->SetBrushFromTexture(FlatNoteTexture);
				}
				else
				{
					NoteBoxes[i]->SetDesiredSizeOverride(FVector2D(64.f, 64.f));
					NoteBoxes[i]->SetBrushFromTexture(NoteTexture);
				}
				
				HSlot->SetVerticalAlignment(VAlign_Center);
				// Example: place notes at different vertical positions
				float VerticalOffset = Info.StaffIndex * -42.5f;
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

float UHackerPianoWidget::GetNoteOffset(Notes Note)
{
	constexpr float SemitoneStep = 42.5f;
	int32 CenterIndex = static_cast<int32>(Notes::SI_1);
	int32 SemitoneOffset = static_cast<int32>(Note) - CenterIndex;
	return SemitoneOffset * -SemitoneStep;
}

FNoteVisualInfo UHackerPianoWidget::GetNoteVisualInfo(Notes Note)
{
	switch (Note)
	{
	case Notes::DO_1:  return { -6, false, false };
	case Notes::REb_1: return { -5, true,  false };
	case Notes::RE_1:  return { -5, false, false };
	case Notes::MIb_1: return { -4, true,  false };
	case Notes::MI_1:  return { -4, false, false };
	case Notes::FA_1:  return { -3, false, false };
	case Notes::SOLb_1:return { -2, true,  false };
	case Notes::SOL_1: return { -2, false, false };
	case Notes::LAb_1: return { -1, true,  false };
	case Notes::LA_1:  return { -1, false, false };
	case Notes::SIb_1: return { 0,  true,  false };
	case Notes::SI_1:  return { 0,  false, false };

	case Notes::DO_2:  return { 1,  false, false };
	case Notes::REb_2: return { 2,  true,  false };
	case Notes::RE_2:  return { 2,  false, false };
	case Notes::MIb_2: return { 3,  true,  false };
	case Notes::MI_2:  return { 3,  false, false };
	case Notes::FA_2:  return { 4,  false, false };
	case Notes::SOLb_2:return { 5,  true,  false };
	case Notes::SOL_2: return { 5,  false, false };
	case Notes::LAb_2: return { 6,  true,  false };
	case Notes::LA_2:  return { 6,  false, false };
	case Notes::SIb_2: return { 7,  true,  false };
	case Notes::SI_2:  return { 7,  false, false };
	}
	return { 0, false, false };
}




