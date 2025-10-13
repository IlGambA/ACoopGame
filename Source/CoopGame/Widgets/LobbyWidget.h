// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "LobbyWidget.generated.h"


class UCharacterDefinition;
class UTextBlock;
class UButton;
class UListView;
class UTileView;
class UEOSGameInstance;
class ACoopGameState;
class ACoopPlayerState;

/**
 * 
 */
UCLASS()
class COOPGAME_API ULobbyWidget : public UUserWidget
{
	GENERATED_BODY()

protected:
	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;

private:
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> LobbyNameText;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UListView> PlayerList;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTileView> CharacterList;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> StartButton;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> LeaveButton;

	UPROPERTY()
	TObjectPtr<ACoopGameState> GameState;

	UPROPERTY()
	TObjectPtr<ACoopPlayerState> PlayerState;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> InviteButton;

	UPROPERTY()
	TObjectPtr<UEOSGameInstance> GameInstance;

	// Timer handles
	FTimerHandle PlayerListUpdateTimerHandle;
	FTimerHandle StartButtonUpdateTimerHandle;
	
	UFUNCTION()
	void SessionNameReplicated(const FName& NewSessionName);

	UFUNCTION()
	void CharacterSelectionReplicated(const UCharacterDefinition* Selected, const UCharacterDefinition* Deselected);

	UFUNCTION()
	void LoadGame();
	
	bool IsHost() const;
	void UpdateStartButtonVisibility();
	void UpdateStartButtonState();

	void RefreshPlayerList();
	void PlayerSelectionIssued(UObject* Item);

	UFUNCTION()
	void OnInviteClicked();

	UFUNCTION()
	void OnLeaveClicked();
};