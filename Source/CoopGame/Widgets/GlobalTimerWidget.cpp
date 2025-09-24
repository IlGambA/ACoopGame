// Fill out your copyright notice in the Description page of Project Settings.


#include "GlobalTimerWidget.h"
#include "Components/TextBlock.h"
#include "CoopGame/Core/CoopGameState.h"
#include "CoopGame/Core/GameModes/GameplayGameMode.h"


void UGlobalTimerWidget::NativeConstruct()
{
	Super::NativeConstruct();
	FText Text;
	TimerMinutes->SetText(Text);
	TimerSeconds->SetText(Text);
	GameStateRef = Cast<ACoopGameState>(GetWorld()->GetGameState());
}

void UGlobalTimerWidget::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);
		
	if (GameStateRef)
	{
		FText Minutes = FText::FromString(FString::FromInt( GameStateRef->GameTimer / 60));
		FText Seconds = FText::FromString(FString::FromInt( GameStateRef->GameTimer % 60  ));
		TimerMinutes->SetText(Minutes);
		TimerSeconds->SetText(Seconds);
	}
}
