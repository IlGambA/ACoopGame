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
#include "CharacterParentClass.generated.h"

UCLASS()
class COOPGAME_API ACharacterParentClass : public ACharacter
{
	GENERATED_BODY()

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
	
	
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
	void ForwardHandleLeft(const FInputActionValue& Value);
	void ForwardHandleRight(const FInputActionValue& Value);
	void ForwardOpenWidget(const FInputActionValue& Value, GameUserWidget WidgetName);
	void ForwardCloseWidget(const FInputActionValue& Value);

};
