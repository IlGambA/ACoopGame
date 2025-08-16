// Fill out your copyright notice in the Description page of Project Settings.


#include "Keypad.h"

// Sets default values
AKeypad::AKeypad()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	// Create the mesh component and set it as root coponent
	KeypadMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh Component"));
	RootComponent = KeypadMesh;
}

// Called when the game starts or when spawned
void AKeypad::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void AKeypad::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

// Do something when player interact with this object
void AKeypad::ExecuteAction()
{
	UE_LOG(LogTemp, Warning, TEXT("INTERACTED"));
}

