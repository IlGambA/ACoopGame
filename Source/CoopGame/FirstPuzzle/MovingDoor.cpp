// Fill out your copyright notice in the Description page of Project Settings.

#include "MovingDoor.h"

// Sets default values
AMovingDoor::AMovingDoor()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	// Create the mesh component and set it as root coponent
	DoorMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh Component"));
	RootComponent = DoorMesh;

	// Initializate the status variables of the door. The initial staus of the door is closed and locked
	bIsOpen = false;
}

// Called when the game starts or when spawned
void AMovingDoor::BeginPlay()
{
	Super::BeginPlay();
	
	ClosedLocation = GetActorLocation();
	OpenLocation = ClosedLocation + SlideMovementVector;

	if (SlideCurve)
	{
		FOnTimelineFloat ProgressFunction;
		ProgressFunction.BindUFunction(this, FName("HandleProgress"));
		DoorTimeline.AddInterpFloat(SlideCurve, ProgressFunction);
	}
}

// Called every frame
void AMovingDoor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	// Update only if timeline if DoorTimeline  is active
	DoorTimeline.TickTimeline(DeltaTime);
}

// Check if the door is open
bool AMovingDoor::IsOpen()
{
	return bIsOpen;
}

// Close door function
void AMovingDoor::CloseDoor_Implementation()
{
	if (!bIsOpen)
		return;

	// if (GEngine)
	// {
	//		GEngine->AddOnScreenDebugMessage(-1, 3.f, FColor::Red, TEXT("CLOSE"));
	// }

	DoorTimeline.Reverse();

	bIsOpen = false;
}

// Open door function
void AMovingDoor::OpenDoor_Implementation()
{
	if (bIsOpen)
		return;

	// if (GEngine)
	// {
	//		GEngine->AddOnScreenDebugMessage(-1, 3.f, FColor::Red, TEXT("OPEN"));
	// }

	DoorTimeline.Play();

	bIsOpen = true;
}

void AMovingDoor::ExecuteAction()
{
	if (!bIsOpen)
	{
		OpenDoor();
	}
	else
	{
		CloseDoor();
	}
}

void AMovingDoor::HandleProgress(float Value)
{
	FVector NewLocation = FMath::Lerp(ClosedLocation, OpenLocation, Value);
	SetActorLocation(NewLocation);
}