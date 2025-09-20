#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "CoopGame/FirstPuzzle/InteractableObjectInterface.h"
#include "PullLever.generated.h"

class UStaticMeshComponent;
class UBoxComponent;
class APiano;
class ACoopGameState;
class AAgentPlayerController;

UCLASS()
class COOPGAME_API APullLever : public AActor, public IInteractableObjectInterface
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	APullLever();

	//Inherited functions from IInteractableObjectInterface
	UFUNCTION(BlueprintCallable)
	virtual void ExecuteAction() override;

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

private:
	//Components
	UPROPERTY(EditAnywhere)
	UStaticMeshComponent* PullLeverMesh;
	
	UPROPERTY(EditAnywhere)
	UBoxComponent* InteractionCollider;

	//References
	UPROPERTY(EditAnywhere)
	TObjectPtr<APiano> PianoRef;

	UPROPERTY()
	ACoopGameState* GameStateRef;
	
	UPROPERTY()
	AAgentPlayerController* AgentPlayerControllerRef;

};
