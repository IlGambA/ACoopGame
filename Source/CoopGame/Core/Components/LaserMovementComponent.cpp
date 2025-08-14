// Fill out your copyright notice in the Description page of Project Settings.


#include "LaserMovementComponent.h"

// Sets default values for this component's properties
ULaserMovementComponent::ULaserMovementComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}


// Called when the game starts
void ULaserMovementComponent::BeginPlay()
{
	Super::BeginPlay();
	StartPoint = GetOwner()->GetActorLocation();
	GetOwner()->SetActorLocation(StartPoint);
	// ...
	
}


// Called every frame
void ULaserMovementComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
	if (GetOwner()->HasAuthority())
	{
		Movement(DeltaTime);

	}
	
	
	// ...
}

void  ULaserMovementComponent::Movement(float DeltaTime)
{
	FVector CurrentLocation = GetOwner()->GetActorLocation();
	float CurrentDist = FVector::Distance(StartPoint, CurrentLocation);
	float MaxDist = FVector::Distance(Offset, StartPoint);

	if (CurrentDist <= MaxDist)
	{
		CurrentLocation += Speed * DeltaTime * Direction;
		GetOwner()->SetActorLocation(CurrentLocation);
	}
	else
	{
		GetOwner()->Destroy();
	}
}

