// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/GameInstance.h"
#include "EOSGameInstance.generated.h"

DECLARE_MULTICAST_DELEGATE(FOnLoginSuccess);

/**
 * 
 */
UCLASS()
class COOPGAME_API UEOSGameInstance : public UGameInstance
{
	GENERATED_BODY()

public:
	FOnLoginSuccess OnLoginSuccess;

	UFUNCTION(BlueprintCallable)
	void Login();

	UFUNCTION(BlueprintCallable)
	void CreateSession();

	UFUNCTION(BlueprintCallable)
	void GetNickname(FString& OutNickname);
	
	UFUNCTION(BlueprintCallable)
	void FindSession();

protected:
	virtual void Init() override;

private:
	class IOnlineSubsystem* onlineSubsystem;
	TSharedPtr<class IOnlineIdentity, ESPMode::ThreadSafe> identityPtr;
	TSharedPtr<class IOnlineSession, ESPMode::ThreadSafe> sessionPtr;
	void LoginCompleted(int numOfPlayers, bool bWasSuccessful, const FUniqueNetId& UserId, const FString& Error);
	void CreateSessionCompleted(FName name, bool bWasSuccessful);
	void FindSessionCompleted(bool bWasSuccessful);

	UPROPERTY(EditDefaultsOnly)
	TSoftObjectPtr<UWorld> GameLevel;
	TSharedPtr<class FOnlineSessionSearch> sessionSearch;
	
};
