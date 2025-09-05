// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "InteractableObjectInterface.h"
#include "Keypad.generated.h"

class UBoxComponent;

UCLASS()
class COOPGAME_API AKeypad : public AActor, public IInteractableObjectInterface
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AKeypad();

	//Inherited functions from IInteractableObjectInterface
	UFUNCTION(BlueprintCallable)
	virtual void ExecuteAction() override;


	UFUNCTION(BlueprintImplementableEvent)
	void ShowUIInteractiveCommand();

	UFUNCTION(BlueprintImplementableEvent)
	void HideUIInteractiveCommand();


	// Get text for the UI prompt function
	FText GetUIPromptText() const;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	// Overlap begin function for interaction box collider
	UFUNCTION()
	void OnInteractionBoxOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, 
		int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

	// Overlap end function for interaction box collider
	UFUNCTION()
	void OnInteractionBoxOverlapEnd(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp,
		int32 OtherBodyIndex);

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Static mesh reference
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Collider Component")
	UBoxComponent* KeypadInteractionCollider;

	// Static mesh reference. Assignable in BP
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Mesh Component")
	UStaticMeshComponent* KeypadMesh;

private:
};