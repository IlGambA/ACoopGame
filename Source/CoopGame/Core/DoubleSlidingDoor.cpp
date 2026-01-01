// Fill out your copyright notice in the Description page of Project Settings.


#include "DoubleSlidingDoor.h"

void ADoubleSlidingDoor::BeginPlay()
{
	Super::BeginPlay();

	LeftClosed = LeftDoor->GetComponentLocation();
	RightClosed = RightDoor->GetComponentLocation();

	const FVector Offset = GetActorRightVector() * 75.f;

	LeftOpen  = LeftClosed  - Offset;
	RightOpen = RightClosed + Offset;
}


void ADoubleSlidingDoor::ApplyDoorTransform(float Alpha)
{
	LeftDoor->SetWorldLocation(FMath::Lerp(LeftClosed, LeftOpen, Alpha));
	RightDoor->SetWorldLocation(FMath::Lerp(RightClosed, RightOpen, Alpha));
}
