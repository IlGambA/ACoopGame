// Fill out your copyright notice in the Description page of Project Settings.


#include "LobbyWidget.h"
#include "Components/TextBlock.h"
#include "Components/ListView.h"
#include "CoopGame/Core/CoopGameState.h"
#include "CoopGame/Core/CoopPlayerState.h"
#include "CoopGame/EOS/EOSGameInstance.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/PlayerState.h"
#include "Components/TileView.h"
#include "CoopGame/Characters/CharacterDefinition.h"
#include "CharacterEntry.h"
#include "Components/Button.h"

void ULobbyWidget::NativeConstruct()
{
	Super::NativeConstruct();
	GameState = Cast<ACoopGameState>(UGameplayStatics::GetGameState(this));

	if (GameState)
	{
		FName lobbyName = GameState->GetSessionName();
		LobbyNameText->SetText(FText::FromName(lobbyName));
		GameState->OnSessionNameReplicated.AddDynamic(this, &ULobbyWidget::SessionNameReplicated);

		PlayerList->SetListItems(GameState->PlayerArray);

		GetWorld()->GetTimerManager().SetTimer(PlayerListUpdateTimerHandle, this, &ULobbyWidget::RefreshPlayerList, 1, true);

		CharacterList->SetListItems(GameState->GetCharacters());
		CharacterList->OnItemSelectionChanged().AddUObject(this, &ULobbyWidget::PlayerSelectionIssued);

		GameState->OnCharacterSelectionReplicated.AddDynamic(this, &ULobbyWidget::CharacterSelectionReplicated);
	}
	PlayerState = GetOwningPlayerState<ACoopPlayerState>();

	StartButton->OnClicked.AddDynamic(this, &ULobbyWidget::LoadGame);

}

void ULobbyWidget::SessionNameReplicated(const FName& newSessionName)
{
	LobbyNameText->SetText(FText::FromName(newSessionName));
}

void ULobbyWidget::CharacterSelectionReplicated(const UCharacterDefinition* selected, const UCharacterDefinition* deselected)
{
	if (selected != nullptr)
	{
		UCharacterEntry* characterEntry = CharacterList->GetEntryWidgetFromItem<UCharacterEntry>(selected);
		characterEntry->SetCharacterSelected(true);
	}

	if (deselected != nullptr)
	{
		UCharacterEntry* characterEntry = CharacterList->GetEntryWidgetFromItem<UCharacterEntry>(deselected);
		characterEntry->SetCharacterSelected(false);
	}

}

void ULobbyWidget::RefreshPlayerList()
{
	if (GameState) 
	{
		PlayerList->SetListItems(GameState->PlayerArray);
	}
	
}

void ULobbyWidget::PlayerSelectionIssued(UObject* Item)
{
	UCharacterDefinition* SelectedCharaterDefinition = Cast<UCharacterDefinition>(Item);
	if (SelectedCharaterDefinition)
	{
		PlayerState->Server_IssueCharacterPicked(SelectedCharaterDefinition);
	}

}

void ULobbyWidget::LoadGame()
{
	UEOSGameInstance* GameInstance = GetGameInstance<UEOSGameInstance>();
	
	if (GameInstance)
	{
		GameInstance->LoadGameLevel();
	}
}
