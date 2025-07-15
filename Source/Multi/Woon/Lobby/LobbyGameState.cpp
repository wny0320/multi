// Fill out your copyright notice in the Description page of Project Settings.


#include "LobbyGameState.h"
#include "LobbyPlayerController.h"
#include "LobbyPlayerState.h"
#include "LobbyWidgetBase.h"
#include "Net/UnrealNetwork.h"
#include "Kismet/GamePlayStatics.h"


void ALobbyGameState::AddPlayerList_Implementation(const FString& InNickname)
{
	PlayerNicknameArray.Add(InNickname);
	OnRep_PlayerListChanged();
}

void ALobbyGameState::OnRep_PlayerListChanged()
{
	ALobbyPlayerController* PC = Cast<ALobbyPlayerController>(UGameplayStatics::GetPlayerController(GetWorld(), 0));
	if (PC)
	{
		if (PC->IsLocalController())
		{
			ULobbyWidgetBase* LobbyWidget = Cast<ULobbyWidgetBase>(PC->LobbyWidgetInstance);
			if (LobbyWidget)
			{
				LobbyWidget->ClearPlayerList();
				for (auto Nickname : PlayerNicknameArray)
				{
					LobbyWidget->AddPlayerList(Nickname);
				}
			}
		}
	}
}

void ALobbyGameState::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(ALobbyGameState, PlayerNicknameArray);
}
