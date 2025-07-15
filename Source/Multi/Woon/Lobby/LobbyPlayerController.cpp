// Fill out your copyright notice in the Description page of Project Settings.


#include "LobbyPlayerController.h"
#include "LobbyPlayerState.h"
#include "../MyGameInstance.h"
#include "GameFramework/PlayerController.h"
#include "LobbyWidgetBase.h"

void ALobbyPlayerController::BeginPlay()
{
	Super::BeginPlay();

	if (IsLocalController())
	{
		if (LobbyWidgetClass)
		{
			LobbyWidgetInstance = CreateWidget(this, LobbyWidgetClass);
			LobbyWidgetInstance->AddToViewport();
		}
		UMyGameInstance* GI = GetGameInstance<UMyGameInstance>();
		if (GI)
		{
			C2S_SetUserNickname(GI->GetUserNickname());
		}
	}

	SetInputMode(FInputModeUIOnly());
	bShowMouseCursor = true;
}

void ALobbyPlayerController::C2S_SetUserNickname_Implementation(const FString& Nickname)
{
	ALobbyPlayerState* PS = GetPlayerState<ALobbyPlayerState>();
	if (PS)
	{
		UE_LOG(LogTemp, Warning, TEXT("%s"), *Nickname);
		PS->UserNickname = Nickname;
	}
}

void ALobbyPlayerController::C2S_GetIp_Implementation()
{
}
