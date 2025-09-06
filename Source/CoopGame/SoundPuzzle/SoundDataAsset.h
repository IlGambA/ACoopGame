// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "SoundDataAsset.generated.h"

/**
 * 
 */
UCLASS()
class COOPGAME_API USoundDataAsset : public UPrimaryDataAsset
{
	GENERATED_BODY()
private:
	UPROPERTY(EditAnywhere)
	TMap<int32, USoundBase*> SoundMap;
public:
	USoundBase* GetKeySound(const int) const;
};
