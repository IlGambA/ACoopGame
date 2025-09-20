#include "PullLever.h"
#include "CoopGame/Characters/Agent/AgentCharacter.h"
#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"
#include "CoopGame/Core/PlayerControllers/AgentPlayerController.h"
#include "CoopGame/SoundPuzzle/Piano.h"
#include "CoopGame/Core/Puzzle/Utils.h"


// Sets default values
APullLever::APullLever()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;
	InteractionCollider = CreateDefaultSubobject<UBoxComponent>(TEXT("Collider Component"));
	InteractionCollider->InitBoxExtent(FVector(30.0f, 30.0f, 30.0f));

	// Set box collision component as root component
	RootComponent = InteractionCollider;

	// Create the mesh component and attach it to root coponent
	PullLeverMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh Component"));
	PullLeverMesh->SetupAttachment(RootComponent);
}

void APullLever::ExecuteAction()
{
	if (AgentPlayerControllerRef && PianoRef)
	{
		TArray<int8> PuzzleSolution = PianoRef->GetPuzzleSolution();
		AgentPlayerControllerRef->SendArrayCode(PuzzleSolution, GameUserWidget::None);
	}
	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(-1, 3.f, FColor::Red, TEXT("SendPuzzleSolution Piano"));
	}
}

// Called when the game starts or when spawned
void APullLever::BeginPlay()
{
	Super::BeginPlay();
	InteractionCollider->OnComponentBeginOverlap.AddDynamic(this, &APullLever::OnInteractionBoxOverlapBegin);
	InteractionCollider->OnComponentEndOverlap.AddDynamic(this, &APullLever::OnInteractionBoxOverlapEnd);
		
	GameStateRef = GetWorld()->GetGameState<ACoopGameState>();

	if (GameStateRef)
	{
		AgentPlayerControllerRef = GameStateRef->AgentPlayerController;
	}
}

void APullLever::OnInteractionBoxOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp,
	int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (!OtherActor || (OtherActor == this))
	{
		return;
	}

	AAgentCharacter* OverlapCharacter = Cast<AAgentCharacter>(OtherActor);
	if (OverlapCharacter)
	{
		// Check if OverlapChracter is the local player. It's needed to execute this event only in local
		if (!OverlapCharacter->IsLocallyControlled())
		{
			return;
		}

		//UE_LOG(LogTemp, Warning, TEXT("BEGIN OVERLAP"));
		OverlapCharacter->SetNearbyInteractableObject(this);
	}
}

void APullLever::OnInteractionBoxOverlapEnd(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp,
	int32 OtherBodyIndex)
{
	if (!OtherActor || (OtherActor == this))
	{
		return;
	}

	AAgentCharacter* OverlapCharacter = Cast<AAgentCharacter>(OtherActor);
	if (OverlapCharacter)
	{
		// Check if OverlapChracter is the local player. It's needed to execute this event only in local
		if (!OverlapCharacter->IsLocallyControlled())
		{
			return;
		}

		//UE_LOG(LogTemp, Warning, TEXT("END OVERLAP"));
		OverlapCharacter->ClearNearbyInteractableObject(this);
	}
}
