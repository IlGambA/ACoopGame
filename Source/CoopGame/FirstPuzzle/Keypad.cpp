// Fill out your copyright notice in the Description page of Project Settings.

#include "Keypad.h"
#include "Components/BoxComponent.h"

// Sets default values
AKeypad::AKeypad()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	// Create the box collision component
	KeypadInteractionCollider = CreateDefaultSubobject<UBoxComponent>(TEXT("Collider Component"));
	KeypadInteractionCollider->InitBoxExtent(FVector(30.0f, 30.0f, 30.0f));

	// Set collision as query only for overlaps events and bind them to their functions
	KeypadInteractionCollider->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	KeypadInteractionCollider->SetCollisionResponseToAllChannels(ECollisionResponse::ECR_Overlap);
	KeypadInteractionCollider->OnComponentBeginOverlap.AddDynamic(this, &AKeypad::OnInteractionBoxOverlapBegin);
	KeypadInteractionCollider->OnComponentEndOverlap.AddDynamic(this, &AKeypad::OnInteractionBoxOverlapEnd);

	// Set box collision component as root component
	RootComponent = KeypadInteractionCollider;


	// Create the mesh component and attach it to root coponent
	KeypadMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh Component"));
	KeypadMesh->SetupAttachment(RootComponent);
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

// --- OVERLAPS FUNCTIONS ---
void AKeypad::OnInteractionBoxOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp,
	int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (GEngine)
		GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Yellow, TEXT("BEGIN OVERLAP"));
}

void AKeypad::OnInteractionBoxOverlapEnd(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp,
	int32 OtherBodyIndex)
{
	if (GEngine)
		GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Yellow, TEXT("END OVERLAP"));
}