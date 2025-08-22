// Fill out your copyright notice in the Description page of Project Settings.


#include "LaserSpawner.h"
#include "Components/BoxComponent.h"
#include "LaserHandler.h"
#include "Kismet/KismetMathLibrary.h"


// Sets default values
ALaserSpawner::ALaserSpawner()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	BoxRef = CreateDefaultSubobject<UBoxComponent>(TEXT("Box Component"));
	RootComponent = BoxRef;
}

// Called when the game starts or when spawned
void ALaserSpawner::BeginPlay()
{
	Super::BeginPlay();
	//Spawning a laser to get actor bounds
	ALaserHandler* TempLaser = GetWorld()->SpawnActor<ALaserHandler>(LaserClass);
	if (TempLaser)
	{
		TempLaser->GetActorBounds(false, LaserOrigin, LaserBoxExtent);
		UE_LOG(LogTemp, Warning, TEXT("Laser spawned"));

		TempLaser->Destroy();
	}
	
	GetWorldTimerManager().SetTimer(
		TimerHandle,              
		this,                     
		&ALaserSpawner::SpawnCalculator,
		5.0f,                     
		true                      
	);
	
}

// Called every frame
void ALaserSpawner::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}
void ALaserSpawner::SpawnCalculator()
{
	GetActorBounds(false, SpawnerOrigin, SpawnerBoxExtent);
	float SpawnerWidth = SpawnerBoxExtent.X * 2;
	

	FRotator SpawnRotation(0.f, 0.f, 0.f);
	FVector SpawnLocation = SpawnerOrigin - SpawnerBoxExtent + Offset;

	FActorSpawnParameters SpawnParams;
	SpawnParams.Owner = this;

	
	float LaserWidth = LaserBoxExtent.X * 2.0f;
	LaserOffset = FVector(LaserWidth, 0.f , 0.f);


	if (HasAuthority() )
	{
		SpawnLaser(SpawnLocation, SpawnRotation, SpawnParams);
	}
}
void ALaserSpawner::SpawnLaser(FVector SpawnLocation, FRotator Rotation, FActorSpawnParameters SpawnParams)
{
	for (int i = 0; i < LaserNumber; ++i)
	{
		if (LaserClass)
		{
			GetWorld()->SpawnActor<ALaserHandler>(LaserClass, SpawnLocation, Rotation, SpawnParams);
			SpawnLocation += LaserOffset + Offset;
		}
		
	}
}

