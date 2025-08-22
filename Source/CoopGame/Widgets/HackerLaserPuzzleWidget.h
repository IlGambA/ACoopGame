// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Engine/CanvasRenderTarget2D.h"
#include "Components/Image.h"
#include "HackerLaserPuzzleWidget.generated.h"

/**
 * 
 */
UCLASS()
class COOPGAME_API UHackerLaserPuzzleWidget : public UUserWidget
{
	GENERATED_BODY()

	virtual void NativeConstruct() override;

public:
	
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Security Feeds")
    TArray<UCanvasRenderTarget2D*> CameraFeeds;

	UPROPERTY(meta = (BindWidget))
	class UImage* CameraFeedImage;

	UPROPERTY(BlueprintReadWrite, Category="Security Feeds")
	int32 CameraFeedIndex;

	UFUNCTION(BlueprintCallable, Category="Security Feeds")
	void SetFeed(int32 Index);
	
	virtual FReply NativeOnKeyDown(const FGeometry& InGeometry, const FKeyEvent& InKeyEvent) override;
	
};
