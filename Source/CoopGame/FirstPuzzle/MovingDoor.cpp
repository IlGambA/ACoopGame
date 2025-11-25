// Fill out your copyright notice in the Description page of Project Settings.

#include "MovingDoor.h"

#include "Components/BoxComponent.h"
#include "CoopGame/Characters/CharacterParentClass.h"
#include "CoopGame/Core/CoopGameState.h"
#include "Kismet/GameplayStatics.h"
#include "Net/UnrealNetwork.h"

// Sets default values
AMovingDoor::AMovingDoor()
{
	PrimaryActorTick.bCanEverTick = false;
	
	InteractionCollider = CreateDefaultSubobject<UBoxComponent>(TEXT("ColliderComponent"));
	InteractionCollider->InitBoxExtent(FVector(30.0f, 30.0f, 30.0f));
	InteractionCollider->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	InteractionCollider->SetCollisionObjectType(ECollisionChannel::ECC_WorldDynamic);
	InteractionCollider->SetCollisionResponseToAllChannels(ECollisionResponse::ECR_Ignore);
	InteractionCollider->SetCollisionResponseToChannel(ECollisionChannel::ECC_Pawn, ECollisionResponse::ECR_Overlap);
	InteractionCollider->OnComponentEndOverlap.AddDynamic(this, &AMovingDoor::OnInteractionBoxOverlapEnd);
	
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
	if (ACoopGameState* GameStateRef = Cast<ACoopGameState>(GetWorld()->GetGameState()))
	{
		GameStateRef->OnAlarmChanged.AddDynamic(this, &AMovingDoor::HandleAlarmChanged);
	}
	ClosedLocation = GetActorLocation();
	//Convert local space vector to world space vector so that the door can move correctly in the world
	if (FixedOffsetMovement)
	{
		OpenLocation = ClosedLocation + GetActorTransform().TransformVector(SlideMovementVector);
	}
	else
	{
		
		float DoorLength = DoorMesh->Bounds.BoxExtent.Y * 2.0f;
		float DoorHeight = DoorMesh->Bounds.BoxExtent.Z * 2.0f;
		float DoorWidth = DoorMesh->Bounds.BoxExtent.X * 2.0f;
		
		FVector LocalOffset = FVector::ZeroVector;

		switch (OpenAxis)
		{
		case EDoorOpenAxis::X:
			LocalOffset = FVector(DoorLength, 0.f, 0.f);
			break;
		case EDoorOpenAxis::Y:
			LocalOffset = FVector(0.f, DoorWidth, 0.f);
			break;
		case EDoorOpenAxis::Z:
			LocalOffset = FVector(0.f, 0.f, DoorHeight);
			break;
		}

		if (ReverseMovement)
		{
			LocalOffset *= -1.f;
		}

		// Move along **local axes** relative to the door’s orientation
		OpenLocation = ClosedLocation + DoorMesh->GetComponentTransform().GetUnitAxis(EAxis::X) * LocalOffset.X
									 + DoorMesh->GetComponentTransform().GetUnitAxis(EAxis::Y) * LocalOffset.Y
									 + DoorMesh->GetComponentTransform().GetUnitAxis(EAxis::Z) * LocalOffset.Z;

	}


	if (SlideCurve)
	{
		FOnTimelineFloat ProgressFunction;
		ProgressFunction.BindUFunction(this, FName("HandleProgress"));
		DoorTimeline.AddInterpFloat(SlideCurve, ProgressFunction);

		// Apply speed multiplier
		DoorTimeline.SetPlayRate(DoorOpenSpeed);
	}


	if (DoorType == EDoorType::Gate)
	{
		OpenDoor();
	}
	
}

void AMovingDoor::OnInteractionBoxOverlapEnd(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Red, TEXT("OVERLAP END"));

	ACharacterParentClass* OverlapCharacter = Cast<ACharacterParentClass>(OtherActor);
	if (OverlapCharacter && DoorType == EDoorType::LevelDoor && bIsOpen && HasAuthority())
	{
		CloseDoor();

		// Schedule Unload after 1 second
		FTimerHandle TimerHandle;
		GetWorldTimerManager().SetTimer(
			TimerHandle,
			this,
			&AMovingDoor::UnloadPreviousLevel,
			1.0f,    // delay
			false    // don't loop
		);
	}
}

void AMovingDoor::UnloadPreviousLevel()
{
	FLatentActionInfo LatentInfo;
	UGameplayStatics::UnloadStreamLevelBySoftObjectPtr(this, PreviousLevel, LatentInfo, false);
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
	//UE_LOG(LogTemp, Warning, TEXT("OPEN DOOR FUNCTION CALL"));
	if (!HasAuthority() || bIsOpen)
	{
		return;
	}
	DoorTimeline.PlayFromStart();

	bIsOpen = true;

	if (DoorType == EDoorType::LevelDoor)
	{
		if (!IsValid(NextLevel.Get()))
		{
			NextLevel.LoadSynchronous();
		}
		FLatentActionInfo LatentInfo;
		UGameplayStatics::LoadStreamLevel(this, NextLevel.ToSoftObjectPath().GetAssetFName(), true, false, LatentInfo);
	}
	
}

// Close door function
void AMovingDoor::CloseDoor()
{
	if (!HasAuthority() || !bIsOpen)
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

void AMovingDoor::HandleAlarmChanged(bool bNewState)
{
	if (DoorType == EDoorType::Gate && HasAuthority())
	{
		if (bNewState)
		{
			CloseDoor();
		}
		else
		{
			OpenDoor();
		}
		
	}
}

// Replicated variables
void AMovingDoor::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(AMovingDoor, bIsOpen);
}