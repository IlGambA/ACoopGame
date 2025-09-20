// Fill out your copyright notice in the Description page of Project Settings.


#include "CoopGame/Core/Puzzle/HackerMonitor.h"
#include "Components/StaticMeshComponent.h"
#include "Components/WidgetComponent.h"


// Sets default values
AHackerMonitor::AHackerMonitor()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
    // Create and setup Static Mesh Component
    MeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MeshComponent"));
    RootComponent = MeshComponent;

    // Create and setup Widget Component
    WidgetComponent = CreateDefaultSubobject<UWidgetComponent>(TEXT("WidgetComponent"));
    WidgetComponent->SetupAttachment(MeshComponent);

    // Configure widget settings
    WidgetComponent->SetDrawAtDesiredSize(true);
    WidgetComponent->SetWidgetSpace(EWidgetSpace::World);
}

// Called when the game starts or when spawned
void AHackerMonitor::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void AHackerMonitor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

