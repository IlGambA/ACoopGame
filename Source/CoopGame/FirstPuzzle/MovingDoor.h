// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "InteractableObjectInterface.h"
#include "Components/TimelineComponent.h"
#include "MovingDoor.generated.h"

UCLASS()
class COOPGAME_API AMovingDoor : public AActor, public IInteractableObjectInterface
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AMovingDoor();
	
	// Close and open door funtions
	UFUNCTION(Server, Reliable)
	void CloseDoor();
	UFUNCTION(Server, Reliable)
	void OpenDoor();

	bool IsOpen();

	//Inherited functions from InteractableObjectInterface
	UFUNCTION(BlueprintCallable)
	virtual void ExecuteAction() override;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Static mesh reference. Assignable in BP
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Mesh Component")
	UStaticMeshComponent* DoorMesh;

	// Curve for animation. Assignable from editor
	UPROPERTY(EditAnywhere, Category = "Door animation curve")
	UCurveFloat* SlideCurve;

	UPROPERTY(EditAnywhere, Category = "Door movement distance vector")
	FVector SlideMovementVector = FVector(0.f, 149.0f, 0.0f);

	// Timeline
	FTimeline DoorTimeline;

	UFUNCTION()
	void HandleProgress(float Value);

private:
	bool bIsLocked;		// Lock/Unlock door status
	bool bIsOpen;		// Open/Close door status

	// Door Locations
	FVector ClosedLocation;
	FVector OpenLocation;
};