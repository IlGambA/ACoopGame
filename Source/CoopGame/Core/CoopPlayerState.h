// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerState.h"
#include "GameFramework/Character.h"
#include "CoopPlayerState.generated.h"

class UCharacterDefinition;
class FLifetimeProperty;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnPickedCharacterReplicated, const UCharacterDefinition*, newPick);

/**
 * 
 */
UCLASS()
class COOPGAME_API ACoopPlayerState : public APlayerState
{
	GENERATED_BODY()

public:

	UFUNCTION(Server, Reliable, WithValidation)
	void Server_IssueCharacterPicked(UCharacterDefinition* newPickedCharacterDefinition);
	TSubclassOf<class ACharacter> GetPickedCharacterClass() const;
	FOnPickedCharacterReplicated OnPickedCharacterReplicated;
	ACoopPlayerState();

	UFUNCTION(BlueprintCallable, Category = "Character")
	UCharacterDefinition* GetPickedCharacterDefinition() const;

private:
	UPROPERTY(ReplicatedUsing = OnRep_PickedCharacter)
	UCharacterDefinition* PickedCharacter;
	
	UFUNCTION()
	void OnRep_PickedCharacter();

protected:
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
	virtual void CopyProperties(APlayerState* PlayerState) override;

};
