// Fill out your copyright notice in the Description page of Project Settings.


#include "LoginMenu.h"
#include "../EOS/EOSGameInstance.h"
#include "Components/Button.h"

void ULoginMenu::NativeConstruct()
{
	Super::NativeConstruct();
	GameInstance = GetGameInstance<UEOSGameInstance>();

	LoginBtn->OnClicked.AddDynamic(this,&ULoginMenu::LoginBtnClicked);
	CreateSessionBtn->SetVisibility(ESlateVisibility::Hidden);
	CreateSessionBtn->OnClicked.AddDynamic(this, &ULoginMenu::CreateSessionBtnClicked);
	FindSessionBtn->OnClicked.AddDynamic(this, &ULoginMenu::FindSessionBtnClicked);

}

void ULoginMenu::LoginBtnClicked()
{
	if (GameInstance)
	{
		GameInstance->Login();
		GameInstance->OnLoginSuccess.AddLambda([this]()
			{
				CreateSessionBtn->SetVisibility(ESlateVisibility::Visible);
			});
	}
}

void ULoginMenu::CreateSessionBtnClicked()
{
	if (GameInstance)
	{
		GameInstance->CreateSession();
	}
}

void ULoginMenu::FindSessionBtnClicked()
{
	if (GameInstance)
	{
		GameInstance->FindSession();
	}
}
