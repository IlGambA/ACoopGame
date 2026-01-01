// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CoopGame/FirstPuzzle/MovingDoor.h"
#include "DoubleSlidingDoor.generated.h"

/**
 * 
 */
UCLASS()
class COOPGAME_API ADoubleSlidingDoor : public AMovingDoor
{
    GENERATED_BODY()

protected:
    virtual void BeginPlay() override;
    virtual void ApplyDoorTransform(float Alpha) override;

    UPROPERTY(VisibleAnywhere)
    UStaticMeshComponent* LeftDoor;

    UPROPERTY(VisibleAnywhere)
    UStaticMeshComponent* RightDoor;

    FVector LeftClosed, LeftOpen;
    FVector RightClosed, RightOpen;
};

