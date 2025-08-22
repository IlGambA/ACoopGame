// Fill out your copyright notice in the Description page of Project Settings.


#include "HackerLaserPuzzleWidget.h"

void UHackerLaserPuzzleWidget::NativeConstruct()
{
	Super::NativeConstruct();
}

void UHackerLaserPuzzleWidget::SetFeed(int32 Index)
{
	if (CameraFeeds.IsValidIndex(Index) && CameraFeedImage)
	{
		CameraFeedIndex = Index;
		FSlateBrush Brush;
		Brush.SetResourceObject(CameraFeeds[Index]);
		CameraFeedImage->SetBrush(Brush);
	}
}

FReply UHackerLaserPuzzleWidget::NativeOnKeyDown(const FGeometry& InGeometry, const FKeyEvent& InKeyEvent)
{
	UE_LOG( LogTemp, Warning, TEXT("Key Pressed: %s"), *InKeyEvent.GetKey().ToString() );
	return Super::NativeOnKeyDown(InGeometry, InKeyEvent);
}
