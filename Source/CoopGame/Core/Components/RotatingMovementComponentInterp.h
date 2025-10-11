// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/RotatingMovementComponent.h"
#include "Net/UnrealNetwork.h"
#include "RotatingMovementComponentInterp.generated.h"

/**
 * 
 */
UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class COOPGAME_API URotatingMovementComponentInterp : public URotatingMovementComponent
{
	GENERATED_BODY()

public:	
	URotatingMovementComponentInterp();

protected:
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

private:
	UPROPERTY(ReplicatedUsing = OnRep_TargetRotation)
	FRotator TargetRotation;

	UFUNCTION()
	void OnRep_TargetRotation();

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Network")
	float InterpSpeed = 10.f;

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
};
