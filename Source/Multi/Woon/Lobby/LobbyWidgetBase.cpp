// Fill out your copyright notice in the Description page of Project Settings.


#include "LobbyWidgetBase.h"
#include "LobbyPlayerListWidget.h"
#include "LobbyGameState.h"
#include "LobbyPlayerState.h"
#include "LobbyPlayerController.h"
#include "Components/Button.h"
#include "Components/ListView.h"
#include "Components/TextBlock.h"
#include "Http.h"

void ULobbyWidgetBase::NativeConstruct()
{
	Super::NativeConstruct();
	if (LeaveButton)
	{
		LeaveButton->OnClicked.AddDynamic(this, &ULobbyWidgetBase::LeaveGame);
	}
	if (SettingsButton)
	{
		LeaveButton->OnClicked.AddDynamic(this, &ULobbyWidgetBase::LeaveGame);
	}
	if (StartGameButton)
	{
		LeaveButton->OnClicked.AddDynamic(this, &ULobbyWidgetBase::LeaveGame);
	}
	ALobbyGameState* LGS = GetWorld()->GetGameState<ALobbyGameState>();
	if (LGS)
	{
		RefreshPlayerList(LGS->PlayerNicknameArray);
	}
	APlayerController* PC = GetOwningPlayer();
	if (PC && PC->IsLocalPlayerController())
	{
		Cast<ALobbyPlayerController>(PC)->C2S_GetIp();
	}
}

void ULobbyWidgetBase::LeaveGame()
{
}

void ULobbyWidgetBase::SettingGame()
{
}

void ULobbyWidgetBase::StartGame()
{
}

void ULobbyWidgetBase::AddPlayerList(FString InNickname)
{
	if (PlayerListView && ListDataClass)
	{
		UUserWidget* NewWidget = CreateWidget(this, ListDataClass);
		UTextBlock* TB = Cast<ULobbyPlayerListWidget>(NewWidget)->NicknameTextBlock;
		if (TB)
		{
			TB->SetText(FText::FromString(InNickname));
		}
		WidgetArray.Add(NewWidget);
		PlayerListView->AddItem(NewWidget);
	}
}

void ULobbyWidgetBase::ClearPlayerList()
{
	for (auto Widget : WidgetArray)
	{
		Widget->RemoveFromParent();
	}
	PlayerListView->ClearListItems();
	WidgetArray.Empty();
}

void ULobbyWidgetBase::RefreshPlayerList(const TArray<FString>& InArray)
{
	for (auto Nickname : InArray)
	{
		AddPlayerList(Nickname);
	}
}
