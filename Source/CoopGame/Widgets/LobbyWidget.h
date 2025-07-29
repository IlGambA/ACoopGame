// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "LobbyWidget.generated.h"


class UCharacterDefinition;

/**
 * 
 */
UCLASS()
class COOPGAME_API ULobbyWidget : public UUserWidget
{
	GENERATED_BODY()
private:
	UPROPERTY(meta=(BindWidget))
	class UTextBlock* LobbyNameText;

	UPROPERTY(meta = (BindWidget))
	class UListView* PlayerList;

	UPROPERTY(meta = (BindWidget))
	class UTileView* CharacterList;

protected:
	virtual void NativeConstruct() override;

private:
	UPROPERTY(meta = (BindWidget))
	class UButton* StartButton;
	UPROPERTY()
	class ACoopGameState* GameState;

	UPROPERTY()
	class ACoopPlayerState* PlayerState;

	UFUNCTION()
	void SessionNameReplicated(const FName& newSessionName);


	FTimerHandle PlayerListUpdateTimerHandle;

	UFUNCTION()
	void CharacterSelectionReplicated(const UCharacterDefinition* selected, const UCharacterDefinition* deselected);

	void RefreshPlayerList();

	void PlayerSelectionIssued(UObject* Item);

	UFUNCTION()
	void LoadGame();
	
};
