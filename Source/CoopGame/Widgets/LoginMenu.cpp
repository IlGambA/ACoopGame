// Fill out your copyright notice in the Description page of Project Settings.


#include "LoginMenu.h"
#include "../EOS/EOSGameInstance.h"
#include "Components/Button.h"
#include "Components/EditableText.h"
#include "Components/ScrollBox.h"
#include "OnlineSessionSettings.h"
#include "LobbyEntry.h"


void ULoginMenu::NativeConstruct()
{
	Super::NativeConstruct();
	GameInstance = GetGameInstance<UEOSGameInstance>();

	LoginBtn->OnClicked.AddDynamic(this,&ULoginMenu::LoginBtnClicked);
	
	//CreateSessionBtn->SetVisibility(ESlateVisibility::Hidden);
	CreateSessionBtn->OnClicked.AddDynamic(this, &ULoginMenu::CreateSessionBtnClicked);
	CreateSessionBtn->SetIsEnabled(false);

	//FindSessionBtn->SetVisibility(ESlateVisibility::Hidden);
	FindSessionBtn->OnClicked.AddDynamic(this, &ULoginMenu::FindSessionBtnClicked);
	
	SessionNameText->OnTextChanged.AddDynamic(this, &ULoginMenu::SessionNameChanged);

	GameInstance->SearchCompleted.AddUObject(this, &ULoginMenu::SessionSearchCompleted);
}

void ULoginMenu::LoginBtnClicked()
{
	if (GameInstance)
	{
		GameInstance->Login();
		/*
		GameInstance->OnLoginSuccess.AddLambda([this]()
			{
				CreateSessionBtn->SetVisibility(ESlateVisibility::Visible);
				FindSessionBtn->SetVisibility(ESlateVisibility::Visible);
			});
		*/
	}
}

void ULoginMenu::CreateSessionBtnClicked()
{
	if (GameInstance)
	{
		GameInstance->CreateSession(FName(SessionNameText->GetText().ToString()));
	}
}

void ULoginMenu::FindSessionBtnClicked()
{
	if (GameInstance)
	{
		GameInstance->FindSession();
	}
}

void ULoginMenu::SessionNameChanged(const FText& text)
{
	CreateSessionBtn->SetIsEnabled(!text.IsEmpty());
}

void ULoginMenu::LobbyEntrySelected(int lobbyEntryIndex)
{
	SelectedLobbyEntryIndex = lobbyEntryIndex;
}

void ULoginMenu::SessionSearchCompleted(const TArray<FOnlineSessionSearchResult>& searchResults)
{
	LobbyListScrollBox->ClearChildren();
	int index = 0;
	for (const FOnlineSessionSearchResult& SearchResult : searchResults)
	{
		FString sessionName = GameInstance->GetSessionName(SearchResult);
		ULobbyEntry* LobbyEntry = CreateWidget<ULobbyEntry>(LobbyListScrollBox, LobbyEntryClass);
		LobbyEntry->InitLobbyEntry(FName(sessionName), index);		
		LobbyListScrollBox->AddChild(LobbyEntry);
		LobbyEntry->OnLobbyEntrySelected.AddDynamic(this, &ULoginMenu::LobbyEntrySelected);
		++index;
	}
}
