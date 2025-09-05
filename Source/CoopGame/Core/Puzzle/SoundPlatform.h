// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "SoundPlatform.generated.h"

class UBoxComponent;
UCLASS()
class COOPGAME_API ASoundPlatform : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ASoundPlatform();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;
private:
	UPROPERTY(EditAnywhere)
	TSubclassOf<USoundBase> Note;
	UPROPERTY(EditAnywhere)
	UBoxComponent* BoxCollision;
};
