// Fill out your copyright notice in the Description page of Project Settings.


#include "CoopPlayerState.h"
#include "Net/UnrealNetwork.h"
#include "CoopGame/Core/CoopGameState.h"
#include "Kismet/GameplayStatics.h"
#include "CoopGame/Characters/CharacterDefinition.h"

//on server
void ACoopPlayerState::Server_IssueCharacterPicked_Implementation(UCharacterDefinition* newPickedCharacterDefinition)
{
	if (newPickedCharacterDefinition == PickedCharacter)
	{
		return;
	}

	ACoopGameState* GameState = Cast<ACoopGameState>(UGameplayStatics::GetGameState(this));
	if (!GameState || GameState->IsCharacterSelected(newPickedCharacterDefinition))
	{
		return;
	}

	GameState->UpdateCharacterSelection(newPickedCharacterDefinition, PickedCharacter);
	PickedCharacter = newPickedCharacterDefinition;
	OnPickedCharacterReplicated.Broadcast(PickedCharacter);
}

bool ACoopPlayerState::Server_IssueCharacterPicked_Validate(UCharacterDefinition* newPickedCharacterDefinition)
{
	return true;
}

TSubclassOf<class ACharacter> ACoopPlayerState::GetPickedCharacterClass() const
{
	if (PickedCharacter != nullptr)
	{
		return PickedCharacter->CharacterClass;
	}
	return nullptr;
}

ACoopPlayerState::ACoopPlayerState()
{
	bReplicates = true;
	NetUpdateFrequency = 100.0f;
}

UCharacterDefinition* ACoopPlayerState::GetPickedCharacterDefinition() const
{
	return PickedCharacter;
}

void ACoopPlayerState::OnRep_PickedCharacter()
{
	OnPickedCharacterReplicated.Broadcast(PickedCharacter);
}

void ACoopPlayerState::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME_CONDITION_NOTIFY(ACoopPlayerState, PickedCharacter, COND_None, REPNOTIFY_Always);
}

void ACoopPlayerState::CopyProperties(APlayerState* PlayerState)
{
	ACoopPlayerState* playerState = Cast< ACoopPlayerState>(PlayerState);
	if (playerState)
	{
		playerState->PickedCharacter = PickedCharacter;
	}
}
