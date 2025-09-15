// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "InputAction.h"
#include "GameFramework/Character.h"
#include "EnhancedInputSubsystemInterface.h"
#include "CoopGame/Core/PlayerControllers/CoopPlayerController.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputActionValue.h"
#include "Logging/LogMacros.h"
#include "CharacterParentClass.generated.h"

class USpringArmComponent;
class UCameraComponent;

DECLARE_LOG_CATEGORY_EXTERN(LogTemplateCharacter, Log, All);

UCLASS()
class COOPGAME_API ACharacterParentClass : public ACharacter
{
	GENERATED_BODY()

	/** Camera boom positioning the camera behind the character */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Camera, meta = (AllowPrivateAccess = "true"))
	USpringArmComponent* CameraBoom;

	/** Follow camera */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Camera, meta = (AllowPrivateAccess = "true"))
	UCameraComponent* FollowCamera;

	/** MappingContext */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	UInputMappingContext* DefaultMappingContext;

	/** Jump Input Action */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	UInputAction* JumpAction;

	/** Move Input Action */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	UInputAction* MoveAction;

	/** Look Input Action */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	UInputAction* LookAction;



public:

	UPROPERTY(EditDefaultsOnly, Category="UI Navigation Input")
	UInputAction* IA_Left;

	UPROPERTY(EditDefaultsOnly, Category="UI Navigation Input")
	UInputAction* IA_Right;

	UPROPERTY(EditDefaultsOnly, Category="Game Interaction")
	UInputAction* IA_CloseWidget;

	UPROPERTY(EditDefaultsOnly, Category="Game Interaction")
	UInputAction* IA_OpenPuzzle1Widget;

	UPROPERTY(EditDefaultsOnly, Category="UI Navigation Input")
	UInputMappingContext* IMC_UI;

	UPROPERTY(EditDefaultsOnly, Category="Game Interaction")
	UInputMappingContext* IMC_Interactions;
	
	// Sets default values for this character's properties
	ACharacterParentClass();

protected:

	// References to UI Mapping context and Input Actions

	/** Called for movement input */
	void Move(const FInputActionValue& Value);

	/** Called for looking input */
	void Look(const FInputActionValue& Value);
	
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
	void ForwardHandleLeft(const FInputActionValue& Value);
	void ForwardHandleRight(const FInputActionValue& Value);
	void ForwardOpenWidget(const FInputActionValue& Value);// , GameUserWidget WidgetName);
	void ForwardCloseWidget(const FInputActionValue& Value);

	/** Returns CameraBoom subobject **/
	FORCEINLINE class USpringArmComponent* GetCameraBoom() const { return CameraBoom; }
	/** Returns FollowCamera subobject **/
	FORCEINLINE class UCameraComponent* GetFollowCamera() const { return FollowCamera; }
};
