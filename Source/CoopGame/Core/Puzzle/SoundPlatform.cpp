// Fill out your copyright notice in the Description page of Project Settings.


#include "SoundPlatform.h"
#include "Components/BoxComponent.h"
#include "Kismet/GameplayStatics.h"

// Sets default values
ASoundPlatform::ASoundPlatform()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;
	StaticMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMesh"));
	RootComponent = StaticMesh;
	BoxCollision = CreateDefaultSubobject<UBoxComponent>(TEXT("BoxCollision"));
	if (BoxCollision)
	{
		BoxCollision->SetupAttachment(RootComponent);
	}

	
}

// Called when the game starts or when spawned
void ASoundPlatform::BeginPlay()
{
	Super::BeginPlay();
	BoxCollision->OnComponentBeginOverlap.AddDynamic(this, &ASoundPlatform::OnBeginOverlap);
}

// Called every frame
void ASoundPlatform::OnBeginOverlap(UPrimitiveComponent* OverlappedComp,
	AActor* OtherActor,
	UPrimitiveComponent* OtherComp,
	int32 OtherBodyIndex,
	bool bFromSweep,
	const FHitResult& SweepResult)
{
	if ( HasAuthority())
	{
		Multicast_PlaySound();
	}
}
void ASoundPlatform::Multicast_PlaySound_Implementation()
{
	PlayKeySound(KeySoundNumber);
	GEngine->AddOnScreenDebugMessage(-1, 5,FColor::Red, FString::FromInt(KeySoundNumber));
	
}
void ASoundPlatform::PlayKeySound(const int32 KeyNumber)
{
	if (SoundAsset)
	{
		Note = SoundAsset->GetKeySound(KeyNumber);
		UGameplayStatics::PlaySoundAtLocation(this, Note, GetActorLocation());
	}
	
}

