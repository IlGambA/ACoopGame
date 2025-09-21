// Fill out your copyright notice in the Description page of Project Settings.


#include "KeypadWidget.h"
#include "Components/Button.h"
#include "Components/TextBlock.h"

bool UKeypadWidget::Initialize()
{
	Super::Initialize();

	//PcRef = Cast<AAgentPlayerController>(GetOwningPlayer());

	//Binding all the buttons

	if (KeyButton0)
	{
		KeyButton0->OnClicked.AddDynamic(this, &UKeypadWidget::OnButton0Clicked);

	}
	if (KeyButton1)
	{
		KeyButton1->OnClicked.AddDynamic(this, &UKeypadWidget::OnButton1Clicked);

	}
	if (KeyButton2)
	{
		KeyButton2->OnClicked.AddDynamic(this, &UKeypadWidget::OnButton2Clicked);

	}
	if (KeyButton3)
	{
		KeyButton3->OnClicked.AddDynamic(this, &UKeypadWidget::OnButton3Clicked);

	}
	if (KeyButton4)
	{
		KeyButton4->OnClicked.AddDynamic(this, &UKeypadWidget::OnButton4Clicked);

	}
	if (KeyButton5)
	{
		KeyButton5->OnClicked.AddDynamic(this, &UKeypadWidget::OnButton5Clicked);

	}
	if (KeyButton6)
	{
		KeyButton6->OnClicked.AddDynamic(this, &UKeypadWidget::OnButton6Clicked);

	}
	if (KeyButton7)
	{
		KeyButton7->OnClicked.AddDynamic(this, &UKeypadWidget::OnButton7Clicked);

	}
	if (KeyButton8)
	{
		KeyButton8->OnClicked.AddDynamic(this, &UKeypadWidget::OnButton8Clicked);

	}
	if (KeyButton9)
	{
		KeyButton9->OnClicked.AddDynamic(this, &UKeypadWidget::OnButton9Clicked);

	}
	if (KeyButtonEnter)
	{
		KeyButtonEnter->OnClicked.AddDynamic(this, &UKeypadWidget::OnButtonEnterClicked);

	}
	if (KeyButtonCancel)
	{
		KeyButtonCancel->OnClicked.AddDynamic(this, &UKeypadWidget::OnButtonCancelClicked);

	}
	MaxCodeNumbers = 4;
	

	return true;
	
}
void UKeypadWidget::DisplayOnScreen(const int32 number)
{
	
	if (FirstSlotText && FirstSlotText->GetText().IsEmpty())
	{
		FirstSlotText->SetText(FText::AsNumber(number));
	}
	else if (SecondSlotText && SecondSlotText->GetText().IsEmpty())
	{
		SecondSlotText->SetText(FText::AsNumber(number));
	}
	else if (ThirdSlotText && ThirdSlotText->GetText().IsEmpty())
	{
		ThirdSlotText->SetText(FText::AsNumber(number));
	}
	else if (FourthSlotText && FourthSlotText->GetText().IsEmpty())
	{
		FourthSlotText->SetText(FText::AsNumber(number));
	}

}
//adding input numbers to a TArray
void UKeypadWidget::AddCodeNumber(const int32 number)
{
	if (InputCode.Num() < MaxCodeNumbers)
	{
		InputCode.Add(number);
		DisplayOnScreen(number);
	}
}
//Centralizing buttons functions
void UKeypadWidget::ButtonClickedHandler(const int32 buttonID)
{
	if (buttonID < 10)
	{
		AddCodeNumber(buttonID);

	}
	else if (buttonID == 10)
	{
		SendCode();
		ClearCode();

		//if (PcRef)
		//{
		//	UE_LOG(LogTemp, Warning, TEXT("agent PC: %s"), *PcRef->GetName());
		//	
		//}

	}
	else if (buttonID == 11)
	{
		ClearCode();
	}

}
void UKeypadWidget::SendCode()
{
	if (InputCode.Num() == MaxCodeNumbers) //checking if all digits are inserted
	{
		//PcRef->SendArrayCode(InputCode, GameUserWidget::DigitDisplay);	// MOVED IN KEYPAD.CPP

		OnCodeEntered.Broadcast(InputCode);		// Send a delegate event

		//Debug purpose
		for (int i = 0; i < InputCode.Num(); ++i)
		{
			UE_LOG(LogTemp, Warning, TEXT("cifra: %d"), InputCode[i]);
		}
	}
	
}

void UKeypadWidget::ClearCode()
{
	InputCode.Empty();
	if (FirstSlotText)
	{
		FirstSlotText->SetText(FText::GetEmpty());
		SecondSlotText->SetText(FText::GetEmpty());
		ThirdSlotText->SetText(FText::GetEmpty());
		FourthSlotText->SetText(FText::GetEmpty());
	}
}
void UKeypadWidget::OnButton0Clicked()
{
	ButtonClickedHandler(0);
}
void UKeypadWidget::OnButton1Clicked()
{
	ButtonClickedHandler(1);

}
void UKeypadWidget::OnButton2Clicked()
{
	ButtonClickedHandler(2);

}
void UKeypadWidget::OnButton3Clicked()
{
	ButtonClickedHandler(3);

}
void UKeypadWidget::OnButton4Clicked()
{
	ButtonClickedHandler(4);

}
void UKeypadWidget::OnButton5Clicked()
{
	ButtonClickedHandler(5);

}
void UKeypadWidget::OnButton6Clicked()
{
	ButtonClickedHandler(6);

}
void UKeypadWidget::OnButton7Clicked()
{
	ButtonClickedHandler(7);

}
void UKeypadWidget::OnButton8Clicked()
{
	ButtonClickedHandler(8);

}
void UKeypadWidget::OnButton9Clicked()
{
	ButtonClickedHandler(9);

}
void UKeypadWidget::OnButtonEnterClicked()
{
	ButtonClickedHandler(10);

}
void UKeypadWidget::OnButtonCancelClicked()
{
	ButtonClickedHandler(11);

}
 
