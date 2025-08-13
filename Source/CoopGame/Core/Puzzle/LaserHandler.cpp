// Fill out your copyright notice in the Description page of Project Settings.


#include "LaserHandler.h"
#include "Components/BoxComponent.h"
// Sets default values
ALaserHandler::ALaserHandler()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	Collider = CreateDefaultSubobject<UBoxComponent>(TEXT("Collider"));
	RootComponent = Collider;
}

// Called when the game starts or when spawned
void ALaserHandler::BeginPlay()
{
	Super::BeginPlay();
	Collider->OnComponentBeginOverlap.AddDynamic(this, &ALaserHandler::OnBeginOverlap);
}

// Called every frame
void ALaserHandler::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}
void ALaserHandler::OnBeginOverlap(UPrimitiveComponent* OverlappedComp,
	AActor* OtherActor,
	UPrimitiveComponent* OtherComp,
	int32 OtherBodyIndex,
	bool bFromSweep,
	const FHitResult& SweepResult)
{
	if (GEngine && bIsReal)
	{
		GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Red, "Hit");

	}
}

