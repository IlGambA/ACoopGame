// Fill out your copyright notice in the Description page of Project Settings.


#include "KeypadWidget.h"
#include "Components/Button.h"
#include "Components/TextBlock.h"
#include "../Core/CoopPlayerController.h"

bool UKeypadWidget::Initialize()
{
	Super::Initialize();

	pcRef = Cast<ACoopPlayerController>(GetOwningPlayer());

	//Binding all the buttons

	if (keyButton0)
	{
		keyButton0->OnClicked.AddDynamic(this, &UKeypadWidget::OnButton0Clicked);

	}
	if (keyButton1)
	{
		keyButton1->OnClicked.AddDynamic(this, &UKeypadWidget::OnButton1Clicked);

	}
	if (keyButton2)
	{
		keyButton2->OnClicked.AddDynamic(this, &UKeypadWidget::OnButton2Clicked);

	}
	if (keyButton3)
	{
		keyButton3->OnClicked.AddDynamic(this, &UKeypadWidget::OnButton3Clicked);

	}
	if (keyButton4)
	{
		keyButton4->OnClicked.AddDynamic(this, &UKeypadWidget::OnButton4Clicked);

	}
	if (keyButton5)
	{
		keyButton5->OnClicked.AddDynamic(this, &UKeypadWidget::OnButton5Clicked);

	}
	if (keyButton6)
	{
		keyButton6->OnClicked.AddDynamic(this, &UKeypadWidget::OnButton6Clicked);

	}
	if (keyButton7)
	{
		keyButton7->OnClicked.AddDynamic(this, &UKeypadWidget::OnButton7Clicked);

	}
	if (keyButton8)
	{
		keyButton8->OnClicked.AddDynamic(this, &UKeypadWidget::OnButton8Clicked);

	}
	if (keyButton9)
	{
		keyButton9->OnClicked.AddDynamic(this, &UKeypadWidget::OnButton9Clicked);

	}
	if (keyButtonEnter)
	{
		keyButtonEnter->OnClicked.AddDynamic(this, &UKeypadWidget::OnButtonEnterClicked);

	}
	if (keyButtonCancel)
	{
		keyButtonCancel->OnClicked.AddDynamic(this, &UKeypadWidget::OnButtonCancelClicked);

	}
	maxCodeNumbers = 4;
	

	return true;
	
}
void UKeypadWidget::displayOnScreen(const int32 number)
{
	
	if (firstSlotText && firstSlotText->GetText().IsEmpty())
	{
		firstSlotText->SetText(FText::AsNumber(number));
	}
	else if (secondSlotText && secondSlotText->GetText().IsEmpty())
	{
		secondSlotText->SetText(FText::AsNumber(number));
	}
	else if (thirdSlotText && thirdSlotText->GetText().IsEmpty())
	{
		thirdSlotText->SetText(FText::AsNumber(number));
	}
	else if (fourthSlotText && fourthSlotText->GetText().IsEmpty())
	{
		fourthSlotText->SetText(FText::AsNumber(number));
	}

}
//adding input numbers to a TArray
void UKeypadWidget::addCodeNumber(const int32 number)
{
	if (inputCode.Num() < maxCodeNumbers)
	{
		inputCode.Add(number);
		displayOnScreen(number);
	}
}
//Centralizing buttons functions
void UKeypadWidget::buttonClickedHandler(const int32 buttonID)
{
	switch (buttonID)
	{
	case(0):
		addCodeNumber(0);
		break;
	case(1):
		addCodeNumber(1);
		break;
	case(2):
		addCodeNumber(2);
		break;
	case(3):
		addCodeNumber(3);
		break;
	case(4):
		addCodeNumber(4);
		break;
	case(5):
		addCodeNumber(5);
		break;
	case(6):
		addCodeNumber(6);
		break;
	case(7):
		addCodeNumber(7);
		break;
	case(8):
		addCodeNumber(8);
		break;
	case(9):
		addCodeNumber(9);
		break;
	case(10):
		
		sendCode();
		break;
	case(11):
		clear();
		break;
	default:
		break;
	}
}
//Debug purpose
void UKeypadWidget::sendCode()
{
	pcRef->Server_SendArrayData(inputCode);
	for (int i = 0; i < inputCode.Num(); ++i)
	{
		UE_LOG(LogTemp, Warning, TEXT("cifra: %d"), inputCode[i]);
	}
}

void UKeypadWidget::clear()
{
	inputCode.Empty();
	if (firstSlotText)
	{
		firstSlotText->SetText(FText::GetEmpty());
		secondSlotText->SetText(FText::GetEmpty());
		thirdSlotText->SetText(FText::GetEmpty());
		fourthSlotText->SetText(FText::GetEmpty());
	}
}
void UKeypadWidget::OnButton0Clicked()
{
	buttonClickedHandler(0);
}
void UKeypadWidget::OnButton1Clicked()
{
	buttonClickedHandler(1);

}
void UKeypadWidget::OnButton2Clicked()
{
	buttonClickedHandler(2);

}
void UKeypadWidget::OnButton3Clicked()
{
	buttonClickedHandler(3);

}
void UKeypadWidget::OnButton4Clicked()
{
	buttonClickedHandler(4);

}
void UKeypadWidget::OnButton5Clicked()
{
	buttonClickedHandler(5);

}
void UKeypadWidget::OnButton6Clicked()
{
	buttonClickedHandler(6);

}
void UKeypadWidget::OnButton7Clicked()
{
	buttonClickedHandler(7);

}
void UKeypadWidget::OnButton8Clicked()
{
	buttonClickedHandler(8);

}
void UKeypadWidget::OnButton9Clicked()
{
	buttonClickedHandler(9);

}
void UKeypadWidget::OnButtonEnterClicked()
{
	buttonClickedHandler(10);

}
void UKeypadWidget::OnButtonCancelClicked()
{
	buttonClickedHandler(11);

}
 
