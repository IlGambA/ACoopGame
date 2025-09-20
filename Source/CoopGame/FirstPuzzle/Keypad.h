// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "InteractableObjectInterface.h"
#include "MovingDoor.h"
#include "Keypad.generated.h"

class UBoxComponent;
class UUserWidget;
class UWidgetComponent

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

	// RPC call from player Character/Controller
	UFUNCTION(Server, Reliable)
	void Server_OpenDoor();

	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Collider reference
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Collider")
	UBoxComponent* KeypadInteractionCollider;

	// Static mesh reference. Assignable in BP
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Mesh")
	UStaticMeshComponent* KeypadMesh;

	// UI reference
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "UI")
	UUserWidget* KeypadUIWidget;

	// Target actor reference
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "TARGET DOOR REFERENCE")
	AMovingDoor* TargetDoor;

	// UI Keypad Widget Component
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	UWidgetComponent* KeypadWidgetComponent;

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
	
	// Widget BP class reference. Assignable from deatils panel
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "UI")
	TSubclassOf<UUserWidget> KeypadUIWidgetClass;

private:
	void ShowUIChangeInputMode();
	void HideUIChangeInputMode();
};