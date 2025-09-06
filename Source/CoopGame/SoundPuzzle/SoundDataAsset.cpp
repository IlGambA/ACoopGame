// Fill out your copyright notice in the Description page of Project Settings.


#include "SoundDataAsset.h"

USoundBase* USoundDataAsset::GetKeySound(const int32 key) const
{
	if (!SoundMap.IsEmpty() && SoundMap.Contains(key))
	{
		return SoundMap[key];
	}
	return nullptr;
}