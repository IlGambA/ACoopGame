// Fill out your copyright notice in the Description page of Project Settings.


#include "HackerLaserPuzzleWidget.h"

#include "Components/TextBlock.h"
#include "Kismet/GameplayStatics.h"

void UHackerLaserPuzzleWidget::NativeConstruct()
{
	Super::NativeConstruct();

	PrevCameraButton->OnClicked.AddDynamic(this, &UHackerLaserPuzzleWidget::OnPrevCameraClicked);
	NextCameraButton->OnClicked.AddDynamic(this, &UHackerLaserPuzzleWidget::OnNextCameraClicked);

	UGameplayStatics::GetAllActorsOfClass(GetWorld(), ASecurityCamera::StaticClass(), SecurityCameras);
	UE_LOG(LogTemp, Display, TEXT("Cameras: %d"), SecurityCameras.Num());
	
	CameraFeedIndex = 0;
	SetFeed();
}

void UHackerLaserPuzzleWidget::NativeDestruct()
{
	Super::NativeDestruct();

	for (int i = 0; i < SecurityCameras.Num(); i++)
	{
		if (ASecurityCamera* sc = Cast<ASecurityCamera>(SecurityCameras[i]))
		{
			sc->SetActive(false);
		}
	}
	
}

void UHackerLaserPuzzleWidget::SetFeed()
{

	if (CameraFeedIndex < 0)
	{
		CameraFeedIndex = SecurityCameras.Num() -1;
	}
	else if (CameraFeedIndex >= SecurityCameras.Num())
	{
		CameraFeedIndex = 0;
	}

	if (CameraRenderTargets.IsValidIndex(CameraFeedIndex) && CameraFeedImage)
	{
		FSlateBrush Brush;
		Brush.SetResourceObject(CameraRenderTargets[CameraFeedIndex]);
		CameraFeedImage->SetBrush(Brush);
	}

	ShownCameraText->SetText(FText::FromString("Displaying Camera: " + FString::FromInt(CameraFeedIndex + 1)));

	//Deactivate all cameras
	for (int32 i = 0; i < SecurityCameras.Num(); i++)
	{
		if (SecurityCameras[i])
		{
			if (ASecurityCamera* camera = Cast<ASecurityCamera>(SecurityCameras[i]))
			{
				camera->SetActive(i == CameraFeedIndex);
				UE_LOG(LogTemp, Display, TEXT("Camera Activated"));
			}
			else
			{
				UE_LOG(LogTemp, Error, TEXT("Security Cameras is NULL"));
			}
		}
	}
}


void UHackerLaserPuzzleWidget::OnLeftKeyPressed()
{
	CameraFeedIndex--;
	SetFeed();
}

void UHackerLaserPuzzleWidget::OnRightKeyPressed()
{
	CameraFeedIndex++;
	SetFeed();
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

