// Fill out your copyright notice in the Description page of Project Settings.


#include "CharacterEntry.h"
#include "Components/TextBlock.h"
#include "Components/Image.h"
#include "CoopGame/Characters/CharacterDefinition.h"

void UCharacterEntry::SetCharacterSelected(bool bIsSelected)
{
	SetIsEnabled(!bIsSelected);
	IconImage->GetDynamicMaterial()->SetScalarParameterValue(SaturationMaterialParamName, bIsSelected ? 0 : 1);
}

void UCharacterEntry::NativeOnListItemObjectSet(UObject* ListItemObject)
{
	IUserObjectListEntry::NativeOnListItemObjectSet(ListItemObject);

	UCharacterDefinition* characterDefinition = Cast< UCharacterDefinition>(ListItemObject);
	if (characterDefinition)
	{
		NameText->SetText(FText::FromName(characterDefinition->CharacterName));
		IconImage->GetDynamicMaterial()->SetTextureParameterValue(IconMaterialParamName, characterDefinition->Icon);

	}


}
