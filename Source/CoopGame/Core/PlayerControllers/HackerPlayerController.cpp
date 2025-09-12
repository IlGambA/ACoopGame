// Fill out your copyright notice in the Description page of Project Settings.


#include "HackerPlayerController.h"
#include "CoopGame/Characters/Hacker/HackerCharacter.h"
#include "Components/WidgetComponent.h"


AHackerPlayerController::AHackerPlayerController()
{
	//UE_LOG( LogTemp, Warning, TEXT("HackerPlayerController Constructor"));
	//static ConstructorHelpers::FClassFinder<UUserWidget> LaserPuzzleWidgetBP(TEXT("/Game/CoopGame/Widgets/ThirdPuzzle/WBP_HackerLaserCameraWidget"));
	//static ConstructorHelpers::FClassFinder<UUserWidget> DigitDisplayWidgetBP(TEXT("/Game/CoopGame/Widgets/FirstPuzzle/WBP_DigitDisplay"));

	//if (LaserPuzzleWidgetBP.Succeeded())
	//{
	//	LaserPuzzleWidgetClass = LaserPuzzleWidgetBP.Class;
	//}
	//if (DigitDisplayWidgetBP.Succeeded())
	//{
	//	DigitDisplayWidgetClass = DigitDisplayWidgetBP.Class;
	//}
	
}

void AHackerPlayerController::ReceiveKeypadCode_Implementation(const TArray<int32>& KeypadCode)
{
	ACoopGameState* GameStateRef = Cast<ACoopGameState>(GetWorld()->GetGameState());
	UE_LOG(LogTemp, Warning, TEXT(" Array size Client: %d"), GameStateRef->PuzzleSolution.Num());
	if (GEngine)
	{
		
		if (!(Cast<UDigitDisplayWidget>(ActiveUIWidget) && ActiveUIWidget->IsInViewport() ))
		{
			GEngine->AddOnScreenDebugMessage(-1, 15.f, FColor::Red, TEXT("DigitDisplayWidgetRef not Instantiated"));
			return;
		}
		UE_LOG(LogTemp, Warning, TEXT("DigitDisplayWidgetRef is %s"), 
			ActiveUIWidget ? TEXT("VALID") : TEXT("NULL"));
		
		Cast<UDigitDisplayWidget>(ActiveUIWidget)->SetDigits(KeypadCode, GameStateRef->PuzzleSolution);
	}
}

void AHackerPlayerController::BeginPlay()
{
	Super::BeginPlay();
}


