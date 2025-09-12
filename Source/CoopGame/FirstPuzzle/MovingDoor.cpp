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
	bIsLocked = true;
}

// Called when the game starts or when spawned
void AMovingDoor::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void AMovingDoor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}


// Check if the door is locked
bool AMovingDoor::IsLocked()
{
	return bIsLocked;
}

// Lock door function
void AMovingDoor::LockDoor()
{
	if (!bIsLocked)
	{
		if (GEngine)
		{
			GEngine->AddOnScreenDebugMessage(-1, 3.f, FColor::Red, TEXT("LOCKED"));
		}

		bIsLocked = true;
	}

	return;
}

// Unlock the door function
void AMovingDoor::UnlockDoor()
{
	if (bIsLocked)
	{
		if (GEngine)
		{
			GEngine->AddOnScreenDebugMessage(-1, 3.f, FColor::Red, TEXT("UNLOCKED"));
		}
		bIsLocked = false;
	}

	return;
}

// Check if the door is open
bool AMovingDoor::IsOpen()
{
	return bIsOpen;
}

// Close door function
void AMovingDoor::CloseDoor()
{
	if (bIsOpen)
	{
		if (GEngine)
		{
			GEngine->AddOnScreenDebugMessage(-1, 3.f, FColor::Red, TEXT("CLOSE"));
		}
		bIsOpen = false;
	}

	return;
}

// Open door function
void AMovingDoor::OpenDoor()
{
	if (!bIsOpen)
	{
		if (GEngine)
		{
			GEngine->AddOnScreenDebugMessage(-1, 3.f, FColor::Red, TEXT("OPEN"));
			// move 160 verso +y
		}
		bIsOpen = true;
	}

	return;
}

void AMovingDoor::ExecuteAction()
{
}