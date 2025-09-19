// Fill out your copyright notice in the Description page of Project Settings.


#include "HackerPlayerController.h"
#include "CoopGame/Characters/Hacker/HackerCharacter.h"
#include "CoopGame/Widgets/HackerSoundDisplay.h"


AHackerPlayerController::AHackerPlayerController()
{
	UE_LOG( LogTemp, Warning, TEXT("HackerPlayerController Constructor"));
	static ConstructorHelpers::FClassFinder<UUserWidget> LaserPuzzleWidgetBP(TEXT("/Game/CoopGame/Widgets/ThirdPuzzle/WBP_HackerLaserCameraWidget"));
	static ConstructorHelpers::FClassFinder<UUserWidget> DigitDisplayWidgetBP(TEXT("/Game/CoopGame/Widgets/FirstPuzzle/WBP_DigitDisplay"));
	static ConstructorHelpers::FClassFinder<UUserWidget> HackerSoundDisplayWidgetBP(TEXT("/Game/CoopGame/Widgets/FourthPuzzle/BP_HackerSoundDisplay"));
	
	if (LaserPuzzleWidgetBP.Succeeded())
	{
		LaserPuzzleWidgetClass = LaserPuzzleWidgetBP.Class;
	}
	if (DigitDisplayWidgetBP.Succeeded())
	{
		DigitDisplayWidgetClass = DigitDisplayWidgetBP.Class;
	}
	if (HackerSoundDisplayWidgetBP.Succeeded())
	{
		UE_LOG( LogTemp, Warning, TEXT("HackerPlayerController Constructor"));
		HackerSoundDisplayClass = HackerSoundDisplayWidgetBP.Class;
	}
	
}

void AHackerPlayerController::ReceiveArrayCode_Implementation(const TArray<int8>& Array, GameUserWidget widget)
{
	ACoopGameState* GameStateRef = Cast<ACoopGameState>(GetWorld()->GetGameState());

	if (ActiveUIWidget && ActiveUIWidget->IsInViewport())
	{
		switch (widget)
		{
		case GameUserWidget::DigitPuzzleWidget:
			Cast<UDigitDisplayWidget>(ActiveUIWidget)->SetDigits(Array, GameStateRef->CodePuzzleSolution);
			break;
		case GameUserWidget::SoundPuzzleWidget:
			Cast<UHackerSoundDisplay>(ActiveUIWidget)->SetNotes(Array, GameStateRef->CodePuzzleSolution);

			break;
		default:
			break;
		}
	}
	else
	{
		if (GEngine)
		{
			GEngine->AddOnScreenDebugMessage(-1, 15.f, FColor::Red, TEXT("Array Received, but there is no Active Widget"));
			return;
		}
	}
}

void AHackerPlayerController::BeginPlay()
{
	Super::BeginPlay();
}


