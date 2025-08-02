// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameStateBase.h"
#include "CoopGameState.generated.h"

class UCharacterDefinition;
class FLifetimeProperty;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnSessionNameReplicated, const FName&, name);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnCharacterSelectionReplicated,const UCharacterDefinition*, selected, const UCharacterDefinition*, deselected);

/**
 * 
 */
UCLASS()
class COOPGAME_API ACoopGameState : public AGameStateBase
{
	GENERATED_BODY()

public:
	FOnSessionNameReplicated OnSessionNameReplicated;
	FOnCharacterSelectionReplicated OnCharacterSelectionReplicated;
	FORCEINLINE FName GetSessionName() const { return SessionName; };
	void SetSessionName(const FName& newSessionName);
	const TArray<UCharacterDefinition*>& GetCharacters() const;
	bool IsCharacterSelected(const UCharacterDefinition* characterToCheck) const;
	void UpdateCharacterSelection(const UCharacterDefinition* selected, const UCharacterDefinition* deselected);
	
private:
	UPROPERTY(ReplicatedUsing = OnRep_SessionName)
	FName SessionName;

	UFUNCTION()
	void OnRep_SessionName();

	UPROPERTY(EditDefaultsOnly)
	TArray<UCharacterDefinition*> Characters;

	TArray<const UCharacterDefinition*> SelectedCharacters;

	UFUNCTION(NetMulticast, Reliable)
	void NetMulticast_UpdatedCharacterSelection(const UCharacterDefinition* selected, const UCharacterDefinition* deselected);

protected:
	/** Returns properties that are replicated for the lifetime of the actor channel */
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

};
