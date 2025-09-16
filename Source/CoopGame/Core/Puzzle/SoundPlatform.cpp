// Fill out your copyright notice in the Description page of Project Settings.


#include "SoundPlatform.h"
#include "Components/BoxComponent.h"
#include "Kismet/GameplayStatics.h"
#include "CoopGame/SoundPuzzle/Piano.h"
#include "CoopGame/Characters/Agent/AgentCharacter.h"
#include "CoopGame/Core/PlayerControllers/AgentPlayerController.h"
#include "CoopGame/Core/CoopGameState.h"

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
	PianoRef = Cast<APiano>(this->GetParentActor());
	GameStateRef = GetWorld()->GetGameState<ACoopGameState>();

	if (GameStateRef)
	{
		PCRef = GameStateRef->AgentPlayerController;
	}

}

// Called every frame
void ASoundPlatform::OnBeginOverlap(UPrimitiveComponent* OverlappedComp,
	AActor* OtherActor,
	UPrimitiveComponent* OtherComp,
	int32 OtherBodyIndex,
	bool bFromSweep,
	const FHitResult& SweepResult)
{
	if (OtherActor->IsA(AAgentCharacter::StaticClass()) && PianoRef)
	{
		if (PCRef && !PianoRef->b_IsPuzzleSolved)
		{
			PianoRef->AddNote(NoteName); //Populating Array		

			TArray<int8> Temp;
			for (int8 i = 0; i < PianoRef->NoteArray.Num(); ++i)
			{
				Temp.Add(static_cast<int8>(PianoRef->NoteArray[i])); //Add this as a function to utility class

			}
			PCRef->SendArrayCode(Temp, GameUserWidget::SoudPuzzleWidget);
		}
		if (HasAuthority())
		{
			Multicast_PlaySound();
		}
	}
}
void ASoundPlatform::Multicast_PlaySound_Implementation()
{
	PlayKeySound(NoteName);
}
void ASoundPlatform::PlayKeySound(Notes NoteID)
{
	if (SoundAsset)
	{
		Note = SoundAsset->GetKeySound(NoteID); //Retrieve associated sound from ID
		UGameplayStatics::PlaySound2D(this, Note);
	}
}
