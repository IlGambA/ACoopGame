// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "InteractableObjectInterface.h"
#include "MovingDoor.generated.h"

UCLASS()
class COOPGAME_API AMovingDoor : public AActor, public IInteractableObjectInterface
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AMovingDoor();

	// Lock and unlock door functions
	bool IsLocked();
	void LockDoor();
	void UnlockDoor();
	
	// Close and open door funtions
	bool IsOpen();
	void CloseDoor();
	void OpenDoor();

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

private:
	bool bIsLocked;		// Lock/Unlock door status
	bool bIsOpen;		// Open/Close door status
};
