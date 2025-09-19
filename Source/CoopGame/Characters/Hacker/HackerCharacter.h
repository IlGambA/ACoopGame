// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CoopGame/Characters/Agent/AgentCharacter.h"
#include "CoopGame/Widgets/GameWidgetParentClass.h"
#include "GameFramework/Character.h"
#include "CoopGame/Widgets/HackerLaserPuzzleWidget.h"
#include "CoopGame/Characters/CharacterParentClass.h"
#include "HackerCharacter.generated.h"

UCLASS()
class COOPGAME_API AHackerCharacter : public ACharacterParentClass
{
	GENERATED_BODY()

private:
	
	UPROPERTY(EditDefaultsOnly, Category="Input")
	UInputAction* IA_OpenPuzzle2Widget;

	UPROPERTY(EditDefaultsOnly, Category="Input")
	UInputAction* IA_OpenPuzzle3Widget;

public:
	// Sets default values for this character's properties
	AHackerCharacter();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
	void ForwardOpenPuzzle1Widget(const FInputActionValue& Value); // To be removed
	void ForwardOpenPuzzle2Widget(const FInputActionValue& Value); // To be removed
	void ForwardOpenPuzzle3Widget(const FInputActionValue& Value); // To be removed
};
