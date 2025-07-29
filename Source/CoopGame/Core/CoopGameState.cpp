// Fill out your copyright notice in the Description page of Project Settings.


#include "CoopGameState.h"
#include "Net/UnrealNetwork.h"
#include "CoopGame/Characters/CharacterDefinition.h"

void ACoopGameState::SetSessionName(const FName& newSessionName)
{
	SessionName = newSessionName;
}

const TArray<class UCharacterDefinition*>& ACoopGameState::GetCharacters() const
{
	return Characters;
}

bool ACoopGameState::IsCharacterSelected(const UCharacterDefinition* characterToCheck) const
{
	return SelectedCharacters.Contains(characterToCheck);
}

void ACoopGameState::UpdateCharacterSelection(const UCharacterDefinition* selected, const UCharacterDefinition* deselected)
{
	if (!HasAuthority()) return;

	if (selected != nullptr)
	{
		SelectedCharacters.Add(selected);
	}
	if(deselected)
	{
		SelectedCharacters.Remove(deselected);
	}

	NetMulticast_UpdatedCharacterSelection(selected,deselected);
}

void ACoopGameState::OnRep_SessionName()
{
	OnSessionNameReplicated.Broadcast(SessionName);
}

void ACoopGameState::NetMulticast_UpdatedCharacterSelection_Implementation(const UCharacterDefinition* selected, const UCharacterDefinition* deselected)
{
	OnCharacterSelectionReplicated.Broadcast(selected, deselected);
}

void ACoopGameState::GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME_CONDITION_NOTIFY(ACoopGameState, SessionName, COND_None, REPNOTIFY_Always);
}
