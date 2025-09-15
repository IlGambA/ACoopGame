// Fill out your copyright notice in the Description page of Project Settings.


#include "HackerPlayerController.h"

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


void AHackerPlayerController::ReceiveKeypadCode_Implementation(const TArray<int32>& KeypadCode)
{
	ACoopGameState* GameStateRef = Cast<ACoopGameState>(GetWorld()->GetGameState());
	UE_LOG(LogTemp, Warning, TEXT(" Array size Client: %d"), GameStateRef->PuzzleSolution.Num());
	
    if (HackerMonitor)
    {
        if (UWidgetComponent* WidgetComponent = HackerMonitor->FindComponentByClass<UWidgetComponent>())
        {
            if (UHackerMonitorWidget* HackerMonitorWidget = Cast<UHackerMonitorWidget>(WidgetComponent->GetUserWidgetObject()))
            {
                if (UWidget* ActiveWidget = HackerMonitorWidget->GetWidgetSwitcher()->GetActiveWidget())
                {
                    if (UDigitDisplayWidget* DigitDisplayWidget = Cast<UDigitDisplayWidget>(ActiveWidget))
                    {
                        DigitDisplayWidget->SetDigits(KeypadCode, GameStateRef->PuzzleSolution);
                    }
                    else
                    {
                        if (GEngine)
                        {
                            GEngine->AddOnScreenDebugMessage(-1, 15.f, FColor::Red, TEXT("Active widget is not DigitDisplayWidget"));
                        }
                    }
                }
            }
            else
            {
                if (GEngine)
                {
                    GEngine->AddOnScreenDebugMessage(-1, 15.f, FColor::Red, TEXT("Cannot cast to HackerMonitorWidget"));
                }
            }
        }
        else
        {
            if (GEngine)
            {
                GEngine->AddOnScreenDebugMessage(-1, 15.f, FColor::Red, TEXT("WidgetComponent not found"));
            }
        }
    }
}
