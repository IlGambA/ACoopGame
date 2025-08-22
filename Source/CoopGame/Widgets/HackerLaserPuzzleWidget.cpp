// Fill out your copyright notice in the Description page of Project Settings.


#include "HackerLaserPuzzleWidget.h"

#include "Components/TextBlock.h"

void UHackerLaserPuzzleWidget::NativeConstruct()
{
	Super::NativeConstruct();

	PrevCameraButton->OnClicked.AddDynamic(this, &UHackerLaserPuzzleWidget::OnPrevCameraClicked);
	NextCameraButton->OnClicked.AddDynamic(this, &UHackerLaserPuzzleWidget::OnNextCameraClicked);
	
	CameraFeedIndex = 0;
	SetIsFocusable(true);
	SetKeyboardFocus();
}

void UHackerLaserPuzzleWidget::SetFeed()
{

	if (CameraFeedIndex < 0)
	{
		CameraFeedIndex = CameraRenderTargets.Num() -1;
	}
	else if (CameraFeedIndex >= CameraRenderTargets.Num())
	{
		CameraFeedIndex = 0;
	}

	ShownCameraText->SetText(FText::FromString("Displaying Camera: " + FString::FromInt(CameraFeedIndex + 1)));
	
	if (CameraRenderTargets.IsValidIndex(CameraFeedIndex) && CameraFeedImage)
	{
		FSlateBrush Brush;
		Brush.SetResourceObject(CameraRenderTargets[CameraFeedIndex]);
		CameraFeedImage->SetBrush(Brush);
	}
}

FReply UHackerLaserPuzzleWidget::NativeOnKeyDown(const FGeometry& InGeometry, const FKeyEvent& InKeyEvent)
{
	CameraFeedIndex += InKeyEvent.GetKey() == EKeys::Left? -1 : InKeyEvent.GetKey() == EKeys::Right? 1 : 0;
	SetFeed();
	return Super::NativeOnKeyDown(InGeometry, InKeyEvent);
}

FReply UHackerLaserPuzzleWidget::NativeOnMouseButtonDown(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
	SetKeyboardFocus();
	return FReply::Handled();
}

void UHackerLaserPuzzleWidget::OnNextCameraClicked()
{
	CameraFeedIndex++;
	SetFeed();
}

void UHackerLaserPuzzleWidget::OnPrevCameraClicked()
{
	CameraFeedIndex--;
	SetFeed();
}

