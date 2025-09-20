// Fill out your copyright notice in the Description page of Project Settings.

#include "Keypad.h"
#include "Components/BoxComponent.h"
#include "CoopGame/Characters/Agent/AgentCharacter.h"
#include <Kismet/GameplayStatics.h>
//#include "Blueprint/UserWidget.h"
#include "CoopGame/Core/PlayerControllers/AgentPlayerController.h"
#include "Components/WidgetComponent.h"



// Sets default values
AKeypad::AKeypad()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	// Create the box collision component
	KeypadInteractionCollider = CreateDefaultSubobject<UBoxComponent>(TEXT("ColliderComponent"));
	KeypadInteractionCollider->InitBoxExtent(FVector(30.0f, 30.0f, 30.0f));

	// Set collision as query only for overlaps events only with pawn
	KeypadInteractionCollider->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	KeypadInteractionCollider->SetCollisionObjectType(ECollisionChannel::ECC_WorldDynamic);
	KeypadInteractionCollider->SetCollisionResponseToAllChannels(ECollisionResponse::ECR_Ignore);
	KeypadInteractionCollider->SetCollisionResponseToChannel(ECollisionChannel::ECC_Pawn, ECollisionResponse::ECR_Overlap);

	// Set box collision component as root component
	RootComponent = KeypadInteractionCollider;

	// Create the mesh component and attach it to root component
	KeypadMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MeshComponent"));
	KeypadMesh->SetupAttachment(RootComponent);

	// Create and setup Widget Component
	KeypadWidgetComponent = CreateDefaultSubobject<UWidgetComponent>(TEXT("KeypadWidgetComponent"));
	KeypadWidgetComponent->SetupAttachment(RootComponent);

	// Configure widget settings
	KeypadWidgetComponent->SetDrawAtDesiredSize(true);
	KeypadWidgetComponent->SetWidgetSpace(EWidgetSpace::Screen);
	KeypadWidgetComponent->SetVisibility(false);
}

// Called when the game starts or when spawned
void AKeypad::BeginPlay()
{
	Super::BeginPlay();

	// Delegate the overlap functions
	KeypadInteractionCollider->OnComponentBeginOverlap.AddDynamic(this, &AKeypad::OnInteractionBoxOverlapBegin);
	KeypadInteractionCollider->OnComponentEndOverlap.AddDynamic(this, &AKeypad::OnInteractionBoxOverlapEnd);

	//// Create KeypadUIWidgetClass istance
	//if (KeypadUIWidgetClass)
	//{
	//	KeypadUIWidget = CreateWidget<UUserWidget>(GetWorld(), KeypadUIWidgetClass);
	//	if (KeypadUIWidget)
	//	{
	//		KeypadUIWidget->AddToViewport();
	//		KeypadUIWidget->SetVisibility(ESlateVisibility::Hidden);
	//	}
	//}
	//else
	//{
	//	UE_LOG(LogTemp, Warning, TEXT("KeypadUIWidgetClass not assigned!"));
	//}
}

// Called every frame
void AKeypad::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

// Do something when player interact with this object
void AKeypad::ExecuteAction()
{
	if (!(KeypadWidgetComponent->IsVisible()))
	{
		ShowUIChangeInputMode();
	}
	else
	{
		HideUIChangeInputMode();
	}	

	//
	//AAgentPlayerController* AgentController = Cast<AAgentPlayerController>(UGameplayStatics::GetPlayerController(this, 0));
	//if (AgentController)
	//{
	//	// RPC call
	//	AgentController->ServerRequestOpenDoor(this);
	//}
	//
}


void AKeypad::ShowUIChangeInputMode()
{
	//KeypadUIWidget->SetVisibility(ESlateVisibility::Visible);
	KeypadWidgetComponent->SetVisibility(true);

	FInputModeGameAndUI InputMode;

	APlayerController* PlayerController = Cast<APlayerController>(UGameplayStatics::GetPlayerController(GetWorld(), 0));
	if (PlayerController)
	{
		AAgentCharacter* AgentRef = Cast<AAgentCharacter>(PlayerController->GetPawn());
		AgentRef->LockCharacterMovement();
		PlayerController->SetInputMode(InputMode);
		PlayerController->SetShowMouseCursor(true);
	}
}

void AKeypad::HideUIChangeInputMode()
{
	//KeypadUIWidget->SetVisibility(ESlateVisibility::Hidden);
	KeypadWidgetComponent->SetVisibility(false);

	FInputModeGameOnly InputMode;

	APlayerController* PlayerController = Cast<APlayerController>(UGameplayStatics::GetPlayerController(GetWorld(), 0));
	if (PlayerController)
	{
		AAgentCharacter* AgentRef = Cast<AAgentCharacter>(PlayerController->GetPawn());
		AgentRef->UnlockCharacterMovement();
		PlayerController->SetInputMode(InputMode);
		PlayerController->SetShowMouseCursor(false);
	}
}


void AKeypad::Server_OpenDoor_Implementation()
{
	if (!HasAuthority())
	{
		return;
	}

	if (TargetDoor)
	{
		if (!TargetDoor->IsOpen())
		{
			TargetDoor->OpenDoor();
		}
		else
		{
			TargetDoor->CloseDoor();
		}
	}		
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("TargetDoor not assigned!"));
	}
}

// --- OVERLAPS FUNCTIONS ---

void AKeypad::OnInteractionBoxOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp,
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

void AKeypad::OnInteractionBoxOverlapEnd(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp,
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