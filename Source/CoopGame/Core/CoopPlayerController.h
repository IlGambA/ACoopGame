// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CoopGame/Widgets/DigitDisplayWidget.h"
#include "GameFramework/PlayerController.h"
#include "CoopPlayerController.generated.h"

//class UDigitDisplayWidget;
/**
 * 
 */
UCLASS()
class COOPGAME_API ACoopPlayerController : public APlayerController
{
	GENERATED_BODY()

public:
	UFUNCTION(Exec)
	void Say(const FString& Message);

protected:

	UPROPERTY()
	UDigitDisplayWidget* DigitDisplayWidgetRef;
	
	virtual void OnRep_PlayerState() override;
	void SetActiveDigitDisplay(UDigitDisplayWidget* Widget);

	UFUNCTION(BlueprintImplementableEvent, meta = (DisplayName = "OnRep_PlayerState"))
	void BP_OnRep_PlayerState();

	/** [CLIENT] -> [SERVER] Invia il messaggio al server per l'inoltro */
	UFUNCTION(Server, Reliable)
	void Server_SendMessage(const FString& Message);

	/** [SERVER] -> [CLIENT] Riceve il messaggio dal server e lo mostra a schermo */
	UFUNCTION(Client, Reliable)
	void Client_ReceiveMessage(const FString& Message, const FString& SenderName);
	

public:
	UFUNCTION(Server, Reliable)
	void Server_SendArrayData(const TArray<int32>& array );
	UFUNCTION(Client, Reliable)
	void Client_ReceiveArrayData(const TArray<int32>& array);


};
