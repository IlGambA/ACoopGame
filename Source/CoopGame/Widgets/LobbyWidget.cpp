// Fill out your copyright notice in the Description page of Project Settings.

#include "LobbyWidget.h"
#include "Components/TextBlock.h"
#include "Components/ListView.h"
#include "CoopGame/Core/CoopGameState.h"
#include "CoopGame/Core/CoopPlayerState.h"
#include "CoopGame/EOS/EOSGameInstance.h"
#include "Kismet/GameplayStatics.h"
#include "Components/TileView.h"
#include "CoopGame/Characters/CharacterDefinition.h"
#include "CharacterEntry.h"
#include "Components/Button.h"
#include "CoopGame/Core/PlayerControllers/CoopPlayerController.h"
#include "Engine/World.h"

void ULobbyWidget::NativeConstruct()
{
	Super::NativeConstruct();
	GameState = Cast<ACoopGameState>(UGameplayStatics::GetGameState(this));
	GameInstance = GetGameInstance<UEOSGameInstance>();
	
	if (GameState)
	{
		FName lobbyName = GameState->GetSessionName();
		LobbyNameText->SetText(FText::FromName(lobbyName));
		GameState->OnSessionNameReplicated.AddDynamic(this, &ULobbyWidget::SessionNameReplicated);

		PlayerList->SetListItems(GameState->PlayerArray);

		GetWorld()->GetTimerManager().SetTimer(PlayerListUpdateTimerHandle, this, &ULobbyWidget::RefreshPlayerList, 0.5f, true);

		CharacterList->SetListItems(GameState->GetCharacters());
		CharacterList->OnItemSelectionChanged().AddUObject(this, &ULobbyWidget::PlayerSelectionIssued);

		GameState->OnCharacterSelectionReplicated.AddDynamic(this, &ULobbyWidget::CharacterSelectionReplicated);
	}

	PlayerState = GetOwningPlayerState<ACoopPlayerState>();

	if (StartButton)
	{
		StartButton->OnClicked.AddDynamic(this, &ULobbyWidget::LoadGame);
		UpdateStartButtonVisibility();
	}

	if (InviteButton)
	{
		InviteButton->OnClicked.AddDynamic(this, &ULobbyWidget::OnInviteClicked);
		InviteButton->SetVisibility(IsHost() ? ESlateVisibility::Visible : ESlateVisibility::Collapsed);
	}
	
	if (LeaveButton)
	{
		LeaveButton->OnClicked.AddDynamic(this, &ULobbyWidget::OnLeaveClicked);
	}
	
	// Timer for update start button
	GetWorld()->GetTimerManager().SetTimer(StartButtonUpdateTimerHandle, this, &ULobbyWidget::UpdateStartButtonState, 0.5f, true);
}

void ULobbyWidget::OnInviteClicked()
{
	if (GameInstance)
	{
		GameInstance->ShowFriendsUI();
	}
}

void ULobbyWidget::OnLeaveClicked()
{
	ACoopPlayerController* PC = GetOwningPlayer<ACoopPlayerController>();
	if (PC)
	{
		if (IsHost())
		{
			if (GameInstance)
			{
				GameInstance->ReturnToMainMenu();
			}
		}
		else
		{
			UE_LOG(LogTemp, Log, TEXT("Client requesting to leave session via RPC."));
			PC->ClientReturnToMainMenuWithTextReason(FText::FromString(TEXT("Leaving session.")));
		}
	}
}

void ULobbyWidget::NativeDestruct()
{
	// Clean timer for avoid crash
	if (GetWorld())
	{
		GetWorld()->GetTimerManager().ClearTimer(PlayerListUpdateTimerHandle);
		GetWorld()->GetTimerManager().ClearTimer(StartButtonUpdateTimerHandle);
	}

	Super::NativeDestruct();
}

void ULobbyWidget::SessionNameReplicated(const FName& NewSessionName)
{
	LobbyNameText->SetText(FText::FromName(NewSessionName));
}

void ULobbyWidget::CharacterSelectionReplicated(const UCharacterDefinition* Selected, const UCharacterDefinition* Deselected)
{
	if (Selected != nullptr)
	{
		UCharacterEntry* characterEntry = CharacterList->GetEntryWidgetFromItem<UCharacterEntry>(Selected);
		if (characterEntry)
		{
			characterEntry->SetCharacterSelected(true);
		}
	}

	if (Deselected != nullptr)
	{
		UCharacterEntry* characterEntry = CharacterList->GetEntryWidgetFromItem<UCharacterEntry>(Deselected);
		if (characterEntry)
		{
			characterEntry->SetCharacterSelected(false);
		}
	}
	
	UpdateStartButtonState();
}

void ULobbyWidget::RefreshPlayerList()
{
	if (GameState)
	{
		PlayerList->SetListItems(GameState->PlayerArray);
		UpdateStartButtonState();
	}
}

void ULobbyWidget::PlayerSelectionIssued(UObject* Item)
{
	UCharacterDefinition* SelectedCharacterDefinition = Cast<UCharacterDefinition>(Item);
	if (SelectedCharacterDefinition && PlayerState)
	{
		PlayerState->Server_IssueCharacterPicked(SelectedCharacterDefinition);
		CharacterList->ClearSelection();
	}
}

void ULobbyWidget::LoadGame()
{
	if (!IsHost())
	{
		UE_LOG(LogTemp, Warning, TEXT("Only host can start the game"));
		return;
	}
	
	if (!GameState || !GameState->CanStartGame())
	{
		UE_LOG(LogTemp, Warning, TEXT("Cannot start game: not all players have selected characters"));
		return;
	}
	
	if (GameInstance)
	{
		GameInstance->LoadGameLevel();
	}
}

bool ULobbyWidget::IsHost() const
{
	if (GameInstance)
	{
		return GameInstance->IsSessionHost();
	}
	return false;
}

void ULobbyWidget::UpdateStartButtonVisibility()
{
	if (StartButton)
	{
		StartButton->SetVisibility(IsHost() ? ESlateVisibility::Visible : ESlateVisibility::Hidden);
	}
}

void ULobbyWidget::UpdateStartButtonState()
{
	if (StartButton && IsHost())
	{
		bool bCanStart = GameState ? GameState->CanStartGame() : false;
		StartButton->SetIsEnabled(bCanStart);
		
		if (bCanStart)
		{
			StartButton->SetToolTipText(FText::FromString(TEXT("Start Game")));
		}
		else
		{
			int32 PlayersReady = GameState ? GameState->GetSelectedCharactersCount() : 0;
			FString TooltipText = FString::Printf(TEXT("Players ready: %d/2"), PlayersReady);
			StartButton->SetToolTipText(FText::FromString(TooltipText));
		}
	}
}