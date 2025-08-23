// Fill out your copyright notice in the Description page of Project Settings.


#include "HackerPlayerController.h"

#include "EnhancedInputSubsystems.h"
#include "CoopGame/Characters/Hacker/HackerCharacter.h"


AHackerPlayerController::AHackerPlayerController()
{
	UE_LOG( LogTemp, Warning, TEXT("HackerPlayerController Constructor"));
	static ConstructorHelpers::FClassFinder<UUserWidget> WidgetBP(TEXT("/Game/CoopGame/Widgets/ThirdPuzzle/WBP_HackerLaserCameraWidget"));
	if (WidgetBP.Succeeded())
	{
		CameraWidgetClass = WidgetBP.Class;
	}
}

void AHackerPlayerController::ReceiveKeypadCode_Implementation(const TArray<int32>& KeypadCode)
{
	ACoopGameState* GameStateRef = Cast<ACoopGameState>(GetWorld()->GetGameState());
	UE_LOG(LogTemp, Warning, TEXT(" Array size Client: %d"), GameStateRef->PuzzleSolution.Num());
	if (GEngine)
	{
		
		if (!DigitDisplayWidgetRef && !IsValid(DigitDisplayWidgetRef))
		{
			GEngine->AddOnScreenDebugMessage(-1, 15.f, FColor::Red, TEXT("DigitDisplayWidgetRef not Instantiated"));
			return;
		}

		UE_LOG(LogTemp, Warning, TEXT("DigitDisplayWidgetRef is %s"), 
			DigitDisplayWidgetRef ? TEXT("VALID") : TEXT("NULL"));
		
		DigitDisplayWidgetRef->SetDigits(KeypadCode, GameStateRef->PuzzleSolution);
	}
}

void AHackerPlayerController::BeginPlay()
{
	Super::BeginPlay();
}

void AHackerPlayerController::SetActiveDigitDisplay(UDigitDisplayWidget* Widget)
{
	DigitDisplayWidgetRef = Widget;
}

void AHackerPlayerController::HandleOpenPuzzle2Widget(const FInputActionValue& Value)
{
	ULocalPlayer* LocalPlayer = GetLocalPlayer();
	if (!(LocalPlayer && CameraWidgetClass))return;

	if (ActiveUIWidget && ActiveUIWidget->IsInViewport())
	{
		HandleCloseWidget(Value);
	}
	
	// Add the widget to the viewport
	ActiveUIWidget = CreateWidget<UHackerLaserPuzzleWidget>(this, CameraWidgetClass);
	if (!ActiveUIWidget)return;
	ActiveUIWidget->AddToViewport();

	// Load UI Navigation Mapping Context
	UEnhancedInputLocalPlayerSubsystem* Subsystem = LocalPlayer->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>();
	if (!Subsystem)return;

	// Add the UI mapping context with a higher priority
	if (AHackerCharacter* HackerChar = Cast<AHackerCharacter>(GetPawn()); HackerChar && HackerChar->IMC_UI)
	{
		Subsystem->AddMappingContext(HackerChar->IMC_UI, 1);
	}
}
