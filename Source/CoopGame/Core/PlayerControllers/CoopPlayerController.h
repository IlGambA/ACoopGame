// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "InputActionValue.h"
#include "CoopGame/Core/CoopGameState.h"
#include "CoopGame/Core/GameModes/GameplayGameMode.h"
#include "GameFramework/PlayerState.h"
#include "CoopGame/Widgets/GameWidgetParentClass.h"
#include "GameFramework/PlayerController.h"
#include "CoopPlayerController.generated.h"

class UGameWidgetParentClass;
class UDigitDisplayWidget;

/**
 * 
 */
UCLASS()
class COOPGAME_API ACoopPlayerController : public APlayerController
{
	GENERATED_BODY()

private:

public:
	UFUNCTION(Exec)
	void Say(const FString& Message);

protected:
	virtual void OnRep_PlayerState() override;

	UFUNCTION(BlueprintImplementableEvent, meta = (DisplayName = "OnRep_PlayerState"))
	void BP_OnRep_PlayerState();

	/** [CLIENT] -> [SERVER] Invia il messaggio al server per l'inoltro */
	UFUNCTION(Server, Reliable)
	void Server_SendMessage(const FString& Message);

	/** [SERVER] -> [CLIENT] Riceve il messaggio dal server e lo mostra a schermo */
	UFUNCTION(Client, Reliable)
	void Client_ReceiveMessage(const FString& Message, const FString& SenderName);

	UPROPERTY()
	UGameWidgetParentClass* ActiveUIWidget;

public:
	
	void HandleLeft(const FInputActionValue& Value);
	void HandleRight(const FInputActionValue& Value);
	void HandleCloseWidget(const FInputActionValue& Value);

	//Debug for code checking
	UFUNCTION(NetMulticast, Reliable)
	void Multicast_ShowDebugMessage(const FString& Message);


};
