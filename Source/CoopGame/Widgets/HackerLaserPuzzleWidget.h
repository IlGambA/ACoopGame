// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameWidgetParentClass.h"
#include "Components/Button.h"
#include "Engine/CanvasRenderTarget2D.h"
#include "Components/Image.h"
#include "Components/TextBlock.h"
#include "CoopGame/Core/Puzzle/SecurityCamera.h"
#include "HackerLaserPuzzleWidget.generated.h"

/**
 * 
 */
UCLASS()
class COOPGAME_API UHackerLaserPuzzleWidget : public UGameWidgetParentClass
{
	GENERATED_BODY()

private:
	
	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;

	UPROPERTY(meta = (BindWidget))
	UImage* CameraFeedImage;

	UPROPERTY(meta=(BindWidget))
	UTextBlock* ShownCameraText;

	UPROPERTY(meta=(BindWidget))
	UButton* NextCameraButton;

	UPROPERTY(meta=(BindWidget))
	UButton* PrevCameraButton;
	
	int32 CameraFeedIndex;

	UFUNCTION(BlueprintCallable, Category="Security Feeds")
	void SetFeed();

	//virtual FReply NativeOnKeyDown(const FGeometry& InGeometry, const FKeyEvent& InKeyEvent) override;
	
	virtual void OnLeftKeyPressed() override;
	virtual void OnRightKeyPressed() override;
	
	UFUNCTION()
	void OnNextCameraClicked();
	UFUNCTION()
	void OnPrevCameraClicked();
	
public:
	
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Security Feeds", meta=(BindWidget))
    TArray<UCanvasRenderTarget2D*> CameraRenderTargets;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Security Feeds", meta=(BindWidget))
	TArray<AActor*> SecurityCameras;
	
};
