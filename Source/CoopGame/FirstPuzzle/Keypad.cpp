// Fill out your copyright notice in the Description page of Project Settings.

#include "CoopGame/FirstPuzzle/Keypad.h"
#include <Kismet/GameplayStatics.h>
#include "Components/WidgetComponent.h"
#include "CoopGame/Core/GameModes/GameplayGameMode.h"
#include "CoopGame/Core/PlayerControllers/AgentPlayerController.h"
#include "CoopGame/Characters/CharacterParentClass.h"
#include "CoopGame/Widgets/KeypadWidget.h"
#include "CoopGame/Core/Puzzle/Utils.h"


// Sets default values
AKeypad::AKeypad()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;

	// Create the mesh component and attach it to root component
	KeypadMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MeshComponent"));
	KeypadMesh->SetupAttachment(RootComponent);

	// Create and setup Widget Component
	KeypadWidgetComponent = CreateDefaultSubobject<UWidgetComponent>(TEXT("KeypadWidgetComponent"));
	KeypadWidgetComponent->SetupAttachment(RootComponent);

	// Configure widget settings
	KeypadWidgetComponent->SetWidgetSpace(EWidgetSpace::World);
	KeypadWidgetComponent->SetVisibility(false);

	AgentPC = nullptr;
}

// Called when the game starts or when spawned
void AKeypad::BeginPlay()
{
	Super::BeginPlay();

	// "Subscribe" to a delegate event on KeypadWideg 
	// when the event occour, execute HandleWidgetCodeSent function
	if (KeypadWidgetComponent)
	{
		if (UUserWidget* UIWidget = KeypadWidgetComponent->GetUserWidgetObject())
		{
			if (UKeypadWidget* KeypadUI = Cast<UKeypadWidget>(UIWidget))
			{
				KeypadUI->OnCodeEntered.AddDynamic(this, &AKeypad::HandleWidgetCodeSent);
			}
		}
	}

	// Set Agent Player Controller
	ACoopGameState* GameStateRef = Cast<ACoopGameState>(GetWorld()->GetGameState());
	AgentPC = GameStateRef->AgentPlayerController;

	Code.Empty();

	switch (this->GetNetMode())
	{
	case ENetMode::NM_ListenServer:
	{
		GenerateNewCode();
		UE_LOG(LogTemp, Warning, TEXT("LISTENER SERVER CODE GENERATED"));
		break;
	}
		

	case ENetMode::NM_Client:
		break;

	default:
		UE_LOG(LogTemp, Warning, TEXT("DIFFERENT NETMODE ERROR"));
	}
}

// Do something when player interact with this object
void AKeypad::ExecuteAction()
{
	if (!(KeypadWidgetComponent->IsVisible()) && AgentPC)
	{
		AgentPC->ServerRequestSaveCodeIntoGameState(this);
		ShowUIChangeInputMode();
	}
	else
	{
		HideUIChangeInputMode();
	}
}

void AKeypad::HandleWidgetCodeSent(const TArray<int8>& SentCode)
{
	if (HasAuthority())
	{
		AgentPC->SendArrayCode(SentCode, GameUserWidget::DigitDisplay);
		AgentPC->ServerRequestCheckCode(this, SentCode);
		UE_LOG(LogTemp, Warning, TEXT("CODE SENT"));
	}
	else
	{
		ACoopGameState* GameStateRef = Cast<ACoopGameState>(GetWorld()->GetGameState());
		Code = GameStateRef->CodePuzzleSolution;
	}
	// Check code locally only to close UI
	if (CheckCode(SentCode))
	{
		UE_LOG(LogTemp, Warning, TEXT("CODE Check"));
		HideUIChangeInputMode();
	}
}

void AKeypad::Server_CheckCode_Implementation(const TArray<int8>& Array)
{
	if (CheckCode(Array))
	{
		HideUIChangeInputMode();
		OpenDoor();
		GenerateNewCode();
		if (IsValid(TargetDoor) && TargetDoor->DoorType == EDoorType::Gate)
		{
			Cast<ACoopGameState>(GetWorld()->GetGameState())->SetAlarm(false);
		}
	}
}

void AKeypad::Server_SaveCodeIntoGameState_Implementation()
{
	ACoopGameState* GameStateRef = Cast<ACoopGameState>(GetWorld()->GetGameState());
	if (GameStateRef)
	{
		GameStateRef->CodePuzzleSolution = Code;
		Utils::DebugShowCode(GameStateRef->CodePuzzleSolution);
	}
}

void AKeypad::ShowUIChangeInputMode()
{
	KeypadWidgetComponent->SetVisibility(true);

	FInputModeGameAndUI InputMode;

	if (AgentPC)
	{
		ACharacterParentClass* CharRef = Cast<ACharacterParentClass>(AgentPC->GetPawn());
		CharRef->LockCharacterMovement();
		AgentPC->SetInputMode(InputMode);
		AgentPC->SetShowMouseCursor(true);
	}
}

void AKeypad::HideUIChangeInputMode()
{
	KeypadWidgetComponent->SetVisibility(false);

	FInputModeGameOnly InputMode;

	if (AgentPC)
	{
		ACharacterParentClass* CharRef = Cast<ACharacterParentClass>(AgentPC->GetPawn());
		CharRef->UnlockCharacterMovement();
		AgentPC->SetInputMode(InputMode);
		AgentPC->SetShowMouseCursor(false);
	}
}

void AKeypad::GenerateNewCode()
{
	Code.Empty();
	Code = Utils::GenerateCode(4);
	//UE_LOG(LogTemp, Warning, TEXT("CODE GENERATED"));
}

void AKeypad::OpenDoor()
{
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

bool AKeypad::CheckCode(const TArray<int8>& Array)
{
	return Utils::CheckEquals(Array, Code);
}