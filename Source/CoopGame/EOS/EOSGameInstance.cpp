// Fill out your copyright notice in the Description page of Project Settings.


#include "EOSGameInstance.h"
#include "OnlineSubsystem.h"
#include "Interfaces/OnlineIdentityInterface.h"
#include "Interfaces/OnlineSessionInterface.h"
#include "OnlineSessionSettings.h"
#include "Kismet/GameplayStatics.h"
#include "Online/OnlineSessionNames.h"

void UEOSGameInstance::Login()
{
	if (identityPtr)
	{
		FOnlineAccountCredentials onlineAccountCredentials;
		onlineAccountCredentials.Type = "AccountPortal";
		onlineAccountCredentials.Id = "";
		onlineAccountCredentials.Token = "";

		identityPtr->Login(0, onlineAccountCredentials);
		
	}
}

void UEOSGameInstance::CreateSession()
{
	if (sessionPtr)
	{
		FOnlineSessionSettings sessionSettings;
		sessionSettings.bAllowInvites = true;
		sessionSettings.bIsDedicated = false;
		sessionSettings.bIsLANMatch = false;
		sessionSettings.bShouldAdvertise = true;
		sessionSettings.bUseLobbiesIfAvailable = true;
		sessionSettings.bUsesPresence = true;
		sessionSettings.bAllowJoinInProgress = true;
		sessionSettings.bAllowJoinViaPresence = true;
		sessionSettings.NumPublicConnections = true;

		sessionSettings.Set(FName("LobbyName"), FString("MyLobby"), EOnlineDataAdvertisementType::ViaOnlineServiceAndPing);

		sessionPtr->CreateSession(0, "Session", sessionSettings);
	}
}

void UEOSGameInstance::GetNickname(FString& OutNickname)
{
	if (identityPtr.IsValid())
	{
		TSharedPtr<const FUniqueNetId> UserId = identityPtr->GetUniquePlayerId(0);
		if (UserId.IsValid())
		{
			OutNickname = identityPtr->GetPlayerNickname(*UserId);
		}
		else
		{
			OutNickname = TEXT("Unknown");
		}
	}
	else
	{
		OutNickname = TEXT("Unknown");
	}
}

void UEOSGameInstance::FindSession()
{
	if (sessionPtr)
	{
		sessionSearch = MakeShareable(new FOnlineSessionSearch);
		sessionSearch->bIsLanQuery = false;
		sessionSearch->MaxSearchResults = 100;
		sessionSearch->QuerySettings.Set(SEARCH_LOBBIES, true, EOnlineComparisonOp::Equals);

		sessionPtr->FindSessions(0, sessionSearch.ToSharedRef());

	}
}

void UEOSGameInstance::Init()
{
	Super::Init();
	onlineSubsystem = IOnlineSubsystem::Get();
	identityPtr = onlineSubsystem->GetIdentityInterface();
	identityPtr->Logout(0);
	identityPtr->OnLoginCompleteDelegates->AddUObject(this, &UEOSGameInstance::LoginCompleted);
	
	sessionPtr = onlineSubsystem->GetSessionInterface();
	sessionPtr->OnCreateSessionCompleteDelegates.AddUObject(this, &UEOSGameInstance::CreateSessionCompleted);
	sessionPtr->OnFindSessionsCompleteDelegates.AddUObject(this, &UEOSGameInstance::FindSessionCompleted);
}

void UEOSGameInstance::LoginCompleted(int numOfPlayers, bool bWasSuccessful, const FUniqueNetId& UserId, const FString& Error)
{
	if (bWasSuccessful)
	{
		UE_LOG(LogTemp, Warning, TEXT("Logged In"))


		FString nickname;
		GetNickname(nickname);

		GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Green, nickname);
		OnLoginSuccess.Broadcast();
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("Logged failed: %s"), *Error)
	}
}

void UEOSGameInstance::CreateSessionCompleted(FName name, bool bWasSuccessful)
{
	if (bWasSuccessful)
	{
		UE_LOG(LogTemp, Warning, TEXT("Session created successfully"))
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("Session created failed"))
	}


	if (!GameLevel.IsValid())
	{
		GameLevel.LoadSynchronous();
	}
	if (GameLevel.IsValid())
	{
		const FName LevelName = FName(*FPackageName::ObjectPathToPackageName(GameLevel.ToString()));
		GetWorld()->ServerTravel(LevelName.ToString() + "?listen");
	}

	

}

void UEOSGameInstance::FindSessionCompleted(bool bWasSuccessful)
{
	for (const FOnlineSessionSearchResult &lobbyFound : sessionSearch->SearchResults) 
	{
		UE_LOG(LogTemp, Warning, TEXT("Found session with id: %s"), *lobbyFound.GetSessionIdStr());
	}
}
