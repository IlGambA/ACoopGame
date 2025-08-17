// Fill out your copyright notice in the Description page of Project Settings.


#include "LaserSpawner.h"
#include "Components/BoxComponent.h"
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
	
}

// Called every frame
void ALaserSpawner::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

