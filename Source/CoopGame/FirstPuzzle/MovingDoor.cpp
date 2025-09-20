// Fill out your copyright notice in the Description page of Project Settings.

#include "MovingDoor.h"
#include "Net/UnrealNetwork.h"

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


// Open door function
void AMovingDoor::OpenDoor()
{
	if (!HasAuthority() || bIsOpen)
	{
		return;
	}

	DoorTimeline.PlayFromStart();

	bIsOpen = true;
}

// Close door function
void AMovingDoor::CloseDoor()
{
	if (!HasAuthority() || bIsOpen)
	{
		return;
	}

	DoorTimeline.Reverse();

	bIsOpen = false;
}

// Check if the door is open
bool AMovingDoor::IsOpen()
{
	return bIsOpen;
}

void AMovingDoor::HandleProgress(float Value)
{
	FVector NewLocation = FMath::Lerp(ClosedLocation, OpenLocation, Value);
	SetActorLocation(NewLocation);
}

// Replicated variables
void AMovingDoor::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(AMovingDoor, bIsOpen);
}