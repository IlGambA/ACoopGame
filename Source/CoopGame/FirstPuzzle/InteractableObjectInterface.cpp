// Fill out your copyright notice in the Description page of Project Settings.

#include "InteractableObjectInterface.h"

// Add default functionality here for any IInteractableObjectInterface functions that are not pure virtual.
void  IInteractableObjectInterface::ExecuteAction()
{
	return;
}

// Get text for the UI prompt function
FText IInteractableObjectInterface::GetUIPromptText() const
{
	return FText::FromString("Press E");
}