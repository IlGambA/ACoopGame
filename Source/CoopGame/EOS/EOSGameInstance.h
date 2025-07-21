// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/GameInstance.h"
#include "EOSGameInstance.generated.h"

namespace EOnJoinSessionCompleteResult
{
	enum Type : int;
}

DECLARE_MULTICAST_DELEGATE(FOnLoginSuccess);
DECLARE_MULTICAST_DELEGATE_OneParam(FOnSessionSearchCompleted, const TArray<FOnlineSessionSearchResult>&/*SearchResults*/);
/**
 * 
 */
UCLASS()
class COOPGAME_API UEOSGameInstance : public UGameInstance
{
	GENERATED_BODY()

public:
	void JoinLobbyBySearchResultIndex(int index);
	FOnLoginSuccess OnLoginSuccess;
	FOnSessionSearchCompleted SearchCompleted;

	UFUNCTION(BlueprintCallable)
	void Login();

	UFUNCTION(BlueprintCallable)
	void CreateSession(const FName& SessionName);

	UFUNCTION(BlueprintCallable)
	void GetNickname(FString& OutNickname);
	
	UFUNCTION(BlueprintCallable)
	void FindSession();

	FORCEINLINE FName GetSessionName() const { return SessionNameKey; }
	FString GetSessionName(const FOnlineSessionSearchResult& searchResult) const;
protected:
	virtual void Init() override;

private:
	TSharedPtr<const FUniqueNetId> LoggedInUserId;
	class IOnlineSubsystem* onlineSubsystem;
	TSharedPtr<class IOnlineIdentity, ESPMode::ThreadSafe> identityPtr;
	TSharedPtr<class IOnlineSession, ESPMode::ThreadSafe> sessionPtr;
	void LoginCompleted(int numOfPlayers, bool bWasSuccessful, const FUniqueNetId& UserId, const FString& Error);
	void CreateSessionCompleted(FName name, bool bWasSuccessful);
	void FindSessionCompleted(bool bWasSuccessful);
	void JoinSessionCompleted(FName SessionName, EOnJoinSessionCompleteResult::Type Result);

	UPROPERTY(EditDefaultsOnly)
	TSoftObjectPtr<UWorld> GameLevel;
	TSharedPtr<class FOnlineSessionSearch> sessionSearch;

	const FName SessionNameKey{ "SessionNameKey" };
};
