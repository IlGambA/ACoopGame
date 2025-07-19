// Fill out your copyright notice in the Description page of Project Settings.


#include "LoginMenu.h"
#include "../EOS/EOSGameInstance.h"
#include "Components/Button.h"
#include "Components/EditableText.h"

void ULoginMenu::NativeConstruct()
{
	Super::NativeConstruct();
	GameInstance = GetGameInstance<UEOSGameInstance>();

	LoginBtn->OnClicked.AddDynamic(this,&ULoginMenu::LoginBtnClicked);
	
	//CreateSessionBtn->SetVisibility(ESlateVisibility::Hidden);
	CreateSessionBtn->OnClicked.AddDynamic(this, &ULoginMenu::CreateSessionBtnClicked);
	CreateSessionBtn->SetIsEnabled(false);

	//FindSessionBtn->SetVisibility(ESlateVisibility::Hidden);
	FindSessionBtn->OnClicked.AddDynamic(this, &ULoginMenu::FindSessionBtnClicked);
	
	SessionNameText->OnTextChanged.AddDynamic(this, &ULoginMenu::SessionNameChanged);

}

void ULoginMenu::LoginBtnClicked()
{
	if (GameInstance)
	{
		GameInstance->Login();
		/*
		GameInstance->OnLoginSuccess.AddLambda([this]()
			{
				CreateSessionBtn->SetVisibility(ESlateVisibility::Visible);
				FindSessionBtn->SetVisibility(ESlateVisibility::Visible);
			});
		*/
	}
}

void ULoginMenu::CreateSessionBtnClicked()
{
	if (GameInstance)
	{
		GameInstance->CreateSession(FName(SessionNameText->GetText().ToString()));
	}
}

void ULoginMenu::FindSessionBtnClicked()
{
	if (GameInstance)
	{
		GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Green, FString(TEXT("BTN CLICKED")));
		GameInstance->FindSession();
	}
}

void ULoginMenu::SessionNameChanged(const FText& text)
{
	CreateSessionBtn->SetIsEnabled(!text.IsEmpty());
}
