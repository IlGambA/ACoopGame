// Fill out your copyright notice in the Description page of Project Settings.


#include "HackerPlayerController.h"
#include "CoopGame/Characters/Hacker/HackerCharacter.h"
#include "CoopGame/Widgets/HackerSoundDisplay.h"

#include "Kismet/GameplayStatics.h"
#include "Components/Widget.h"
#include "Components/WidgetComponent.h"
#include "Components/WidgetSwitcher.h"

#include "CoopGame/Characters/Hacker/HackerCharacter.h"
#include "CoopGame/Widgets/HackerMonitorWidget.h"
#include "CoopGame/Core/Puzzle/HackerMonitor.h"
#include "CoopGame/Widgets/DigitDisplayWidget.h"

void AHackerPlayerController::BeginPlay()
{
    Super::BeginPlay();

    TArray<AActor*> FoundActors;
    UGameplayStatics::GetAllActorsOfClass(GetWorld(), AHackerMonitor::StaticClass(), FoundActors);

    if (FoundActors.Num() > 0)
    {
        HackerMonitor = Cast<AHackerMonitor>(FoundActors[0]);
        if (HackerMonitor)
        {
            UE_LOG(LogTemp, Warning, TEXT("HackerMonitor found successfully!"));
        }
    }
    else
    {
        UE_LOG(LogTemp, Error, TEXT("No HackerMonitor found in scene!"));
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
