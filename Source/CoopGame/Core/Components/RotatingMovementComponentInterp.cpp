// Fill out your copyright notice in the Description page of Project Settings.


#include "RotatingMovementComponentInterp.h"

URotatingMovementComponentInterp::URotatingMovementComponentInterp()
{
	SetIsReplicatedByDefault(true);
	bRotationInLocalSpace = false;
}

void URotatingMovementComponentInterp::TickComponent(float DeltaTime, ELevelTick TickType,
	FActorComponentTickFunction* ThisTickFunction)
{
	if (!ShouldSkipUpdate(DeltaTime))
	{
		AActor* Owner = GetOwner();
		if (!Owner) return;

		if (Owner->HasAuthority())
		{
			Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

			// Replicate new rotation
			TargetRotation = Owner->GetActorRotation();
		}
		else
		{
			// Client interpolation
			FRotator CurrentRot = Owner->GetActorRotation();
			FRotator SmoothedRot = FMath::RInterpTo(CurrentRot, TargetRotation, DeltaTime, InterpSpeed);
			Owner->SetActorRotation(SmoothedRot);
		}
	}
}


void URotatingMovementComponentInterp::OnRep_TargetRotation()
{
	
}

void URotatingMovementComponentInterp::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(URotatingMovementComponentInterp, TargetRotation);
}