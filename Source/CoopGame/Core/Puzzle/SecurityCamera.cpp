// Fill out your copyright notice in the Description page of Project Settings.


#include "SecurityCamera.h"

// Sets default values
ASecurityCamera::ASecurityCamera()
{
	CameraCapture = FindComponentByClass<USceneCaptureComponent2D>();
	if (IsValid(CameraCapture))
	{
		CameraCapture->bCaptureEveryFrame = false;
		CameraCapture->bCaptureOnMovement = false;
	}
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;

}

// Called when the game starts or when spawned
void ASecurityCamera::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void ASecurityCamera::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void ASecurityCamera::SetActive(bool bIsActive)
{
	if (CameraCapture)
	{
		CameraCapture->bCaptureEveryFrame = bIsActive;
		CameraCapture->bCaptureOnMovement = bIsActive;
		PrimaryActorTick.bCanEverTick = bIsActive;
	}
}


