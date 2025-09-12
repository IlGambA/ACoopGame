// Copyright Epic Games, Inc. All Rights Reserved.

#include "AgentCharacter.h"
#include "Engine/LocalPlayer.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "GameFramework/Controller.h"
#include "CoopGame/FirstPuzzle/InteractableObjectInterface.h"

DEFINE_LOG_CATEGORY(LogTemplateCharacter);

//////////////////////////////////////////////////////////////////////////
// AAgentCharacter

AAgentCharacter::AAgentCharacter()
{
	// Set size for collision capsule
	GetCapsuleComponent()->InitCapsuleSize(42.f, 96.0f);
		
	// Don't rotate when the controller rotates. Let that just affect the camera.
	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;

	// Configure character movement
	GetCharacterMovement()->bOrientRotationToMovement = true; // Character moves in the direction of input...	
	GetCharacterMovement()->RotationRate = FRotator(0.0f, 500.0f, 0.0f); // ...at this rotation rate

	// Note: For faster iteration times these variables, and many more, can be tweaked in the Character Blueprint
	// instead of recompiling to adjust them
	GetCharacterMovement()->JumpZVelocity = 700.f;
	GetCharacterMovement()->AirControl = 0.35f;
	GetCharacterMovement()->MaxWalkSpeed = 500.f;
	GetCharacterMovement()->MinAnalogWalkSpeed = 20.f;
	GetCharacterMovement()->BrakingDecelerationWalking = 2000.f;
	GetCharacterMovement()->BrakingDecelerationFalling = 1500.0f;

	// Create a camera boom (pulls in towards the player if there is a collision)
	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
	CameraBoom->SetupAttachment(RootComponent);
	CameraBoom->TargetArmLength = 400.0f; // The camera follows at this distance behind the character	
	CameraBoom->bUsePawnControlRotation = true; // Rotate the arm based on the controller

	// Create a follow camera
	FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
	FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName); // Attach the camera to the end of the boom and let the boom adjust to match the controller orientation
	FollowCamera->bUsePawnControlRotation = false; // Camera does not rotate relative to arm

	/* 
	// BRUTE FORCE LOADAING. DA APPROFONDIRE PERCHE' NON FUNZIONA
	// Load Widget BP Class
	static ConstructorHelpers::FClassFinder<UUserWidget> WidgetBPClass(TEXT("/CoopGame/Widgets/UI_Prompt/WBP_InteractPrompt.uasset"));
	if (WidgetBPClass.Succeeded())
	{
		InteractWidgetClass = WidgetBPClass.Class;
	}
	*/

	// Note: The skeletal mesh and anim blueprint references on the Mesh component (inherited from Character) 
	// are set in the derived blueprint asset named ThirdPersonCharacter (to avoid direct content references in C++)
}

void AAgentCharacter::BeginPlay()
{
	// Call the base class  
	Super::BeginPlay();

	// Create prompt UI widget, but not show it
	if (InteractUIWidgetClass)
	{
		InteractUIWidget = CreateWidget<UUserWidget>(GetWorld(), InteractUIWidgetClass);
		if (InteractUIWidget)
		{
			InteractUIWidget->AddToViewport();
			HideUIPrompt();
		}
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("InteractWidgetClass not assigned!"));
	}
}

//////////////////////////////////////////////////////////////////////////
// Input

void AAgentCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	// Add Input Mapping Context
	if (APlayerController* PlayerController = Cast<APlayerController>(GetController()))
	{
		Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PlayerController->GetLocalPlayer());
		if (Subsystem)
		{
			Subsystem->AddMappingContext(GameplayMappingContext, 0);
		}
	}
	
	// Set up action bindings
	if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent)) {
		
		// Jumping
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Started, this, &ACharacter::Jump);
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Completed, this, &ACharacter::StopJumping);

		// Moving
		EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &AAgentCharacter::Move);

		// Looking
		EnhancedInputComponent->BindAction(LookAction, ETriggerEvent::Triggered, this, &AAgentCharacter::Look);

		// Interact
		EnhancedInputComponent->BindAction(InteractAction, ETriggerEvent::Started, this, &AAgentCharacter::Interact);
	}
	else
	{
		UE_LOG(LogTemplateCharacter, Error, TEXT("'%s' Failed to find an Enhanced Input component! This template is built to use the Enhanced Input system. If you intend to use the legacy system, then you will need to update this C++ file."), *GetNameSafe(this));
	}
}

void AAgentCharacter::Move(const FInputActionValue& Value)
{
	// input is a Vector2D
	FVector2D MovementVector = Value.Get<FVector2D>();

	if (Controller != nullptr)
	{
		// find out which way is forward
		const FRotator Rotation = Controller->GetControlRotation();
		const FRotator YawRotation(0, Rotation.Yaw, 0);

		// get forward vector
		const FVector ForwardDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);
	
		// get right vector 
		const FVector RightDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);

		// add movement 
		AddMovementInput(ForwardDirection, MovementVector.Y);
		AddMovementInput(RightDirection, MovementVector.X);
	}
}

void AAgentCharacter::Look(const FInputActionValue& Value)
{
	// input is a Vector2D
	FVector2D LookAxisVector = Value.Get<FVector2D>();

	if (Controller != nullptr)
	{
		// add yaw and pitch input to controller
		AddControllerYawInput(LookAxisVector.X);
		AddControllerPitchInput(LookAxisVector.Y);
	}
}

void AAgentCharacter::Interact()
{
	ShowUIPrompt();

	if (NearbyInteractableObject && NearbyInteractableObject->Implements<UInteractableObjectInterface>())
	{
		(Cast<IInteractableObjectInterface>(NearbyInteractableObject))->ExecuteAction();
	}

	HideUIPrompt();
}

///////////////////////////////////////////////////////////////////////////////////////////////

// Set the player's most nearby object. This function will be called by the instance of the object closest to the player
void AAgentCharacter::SetNearbyInteractableObject(AActor* InteractableObject)
{
	NearbyInteractableObject = InteractableObject;

	// Check if any of this objects are nullptr and if InteractableObject implements InteractableObjectInterface
	if (!InteractableObject || !InteractUIWidget || !(InteractableObject->Implements<UInteractableObjectInterface>()))
	{
		UE_LOG(LogTemp, Warning, TEXT("ERROR INTERACTABLE OBJECT REFERENCE"));
		return;
	}

	// Get object's prompt text
	FText InteractionText;
	IInteractableObjectInterface* obj = Cast<IInteractableObjectInterface>(InteractableObject);
	if (obj)
	{
		InteractionText = obj->GetUIPromptText();
		//UE_LOG(LogTemp, Warning, TEXT("TEXT OK"));
	}

	// Update UI widget
	UTextBlock* TextBlock = Cast<UTextBlock>(InteractUIWidget->GetWidgetFromName(TEXT("TextBlock_Prompt")));
	if (TextBlock)
	{
		TextBlock->SetText(InteractionText);
		//UE_LOG(LogTemp, Warning, TEXT("TEXTBLOCK OK"));
	}

	ShowUIPrompt();
}

// Clear the player's nearby object. This function will be called by the player instance of the object closest to the player
void AAgentCharacter::ClearNearbyInteractableObject(AActor* InteractableObject)
{
	if (NearbyInteractableObject == InteractableObject)
	{
		NearbyInteractableObject = nullptr;

		HideUIPrompt();
	}
}

void AAgentCharacter::LockCharacterMovement() const
{
	if (Subsystem)
	{
		Subsystem->RemoveMappingContext(GameplayMappingContext);	// Remove gameplay mapping context
		Subsystem->AddMappingContext(UIMappingContext, 1);			// Add UI mapping mapping context
	}
}

void AAgentCharacter::UnlockCharacterMovement() const
{
	if (Subsystem)
	{
		Subsystem->RemoveMappingContext(UIMappingContext);			// Remove UI mapping context
		Subsystem->AddMappingContext(GameplayMappingContext, 0);	// Add gameplay mapping context
	}
}

void AAgentCharacter::ShowUIPrompt()
{
	if (InteractUIWidget && !(InteractUIWidget->IsVisible()))
	{
		InteractUIWidget->SetVisibility(ESlateVisibility::Visible);
	}
}

void AAgentCharacter::HideUIPrompt()
{
	if (InteractUIWidget && InteractUIWidget->IsVisible())
	{
		InteractUIWidget->SetVisibility(ESlateVisibility::Hidden);
	}
}

