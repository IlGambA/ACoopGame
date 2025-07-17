// Fill out your copyright notice in the Description page of Project Settings.


#include "LoginMenu.h"
#include "../EOS/EOSGameInstance.h"
#include "Components/Button.h"

void ULoginMenu::NativeConstruct()
{
	Super::NativeConstruct();
	GameInstance = GetGameInstance<UEOSGameInstance>();

	LoginBtn->OnClicked.AddDynamic(this,&ULoginMenu::LoginBtnClicked);

}

void ULoginMenu::LoginBtnClicked()
{
	if (GameInstance)
	{
		GameInstance->Login();
	}
}
