// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "LaserSpawner.generated.h"


class UBoxComponent;
class ALaserHandler;

UCLASS()
class COOPGAME_API ALaserSpawner : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ALaserSpawner();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;
private:
	UPROPERTY(EditAnywhere)
	UBoxComponent* BoxRef;
	UPROPERTY()
	ALaserHandler* LaserRef;


	FVector SpawnerOrigin;
	FVector SpawnerBoxExtent;

	FVector LaserOrigin;
	FVector LaserBoxExtent;
	FVector LaserOffset;

	UPROPERTY(EditAnywhere)
	FVector Offset;

	FTimerHandle TimerHandle;

	UPROPERTY(EditAnywhere, Category = "Spawning")
	TSubclassOf<ALaserHandler> LaserClass;

	UPROPERTY(EditAnywhere)
	int LaserNumber = 5;
	void SpawnCalculator();
	void SpawnLaser(FVector, FRotator, FActorSpawnParameters);
	
};
