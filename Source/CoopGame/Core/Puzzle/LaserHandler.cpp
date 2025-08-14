// Fill out your copyright notice in the Description page of Project Settings.


#include "LaserHandler.h"
#include "Components/BoxComponent.h"
#include "RespawnPoint.h"
#include "Kismet/GameplayStatics.h"
#include "CoopGame/Characters/Agent/AgentCharacter.h"

// Sets default values
ALaserHandler::ALaserHandler()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;
	Collider = CreateDefaultSubobject<UBoxComponent>(TEXT("Collider"));
	RootComponent = Collider;
	bReplicates = true;
	SetReplicateMovement(true);
}

// Called when the game starts or when spawned
void ALaserHandler::BeginPlay()
{
	Super::BeginPlay();
	RespawnPointRef = Cast<ARespawnPoint>(UGameplayStatics::GetActorOfClass(this, ARespawnPoint::StaticClass()));
	if (Collider)
	{
		Collider->OnComponentBeginOverlap.AddDynamic(this, &ALaserHandler::OnBeginOverlap);

	}
	
}

void ALaserHandler::OnBeginOverlap(UPrimitiveComponent* OverlappedComp,
	AActor* OtherActor,
	UPrimitiveComponent* OtherComp,
	int32 OtherBodyIndex,
	bool bFromSweep,
	const FHitResult& SweepResult)
{
	if (GEngine && bIsReal && OtherActor->IsA(AAgentCharacter::StaticClass()) && RespawnPointRef)
	{
		GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Red, "Hit");
		//Checking if the instance has authority, otherwise an RPC gets called
		if (HasAuthority())
		{
			OtherActor->SetActorLocation(RespawnPointRef->RespawnPosition, false);

		}
		else
		{
			Server_HandleHit(OtherActor);
		}
		
	}
}

void ALaserHandler::Server_HandleHit_Implementation(AActor* HitPlayer)
{
	HitPlayer->SetActorLocation(RespawnPointRef->RespawnPosition, false);
}

