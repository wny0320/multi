// Fill out your copyright notice in the Description page of Project Settings.


#include "LobbyWidgetBase.h"
#include "LobbyPlayerListWidget.h"
#include "LobbyGameState.h"
#include "LobbyPlayerState.h"
#include "LobbyPlayerController.h"
#include "Components/Button.h"
#include "Components/ListView.h"
#include "Components/TextBlock.h"
#include "../Network/NetworkGameInstance.h"
#include "Kismet/GameplayStatics.h"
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
		SettingsButton->OnClicked.AddDynamic(this, &ULobbyWidgetBase::SettingGame);
	}
	if (StartGameButton)
	{
		if (GetOwningPlayer()->HasAuthority())
		{
			StartGameButton->SetVisibility(ESlateVisibility::Visible);
			StartGameButton->OnClicked.AddDynamic(this, &ULobbyWidgetBase::StartGame);
		}
		else
		{
			StartGameButton->SetVisibility(ESlateVisibility::Collapsed);
		}
	}
	UNetworkGameInstance* GI = GetGameInstance<UNetworkGameInstance>();
	if (GI)
	{
		GI->OnSessionUpdated.AddDynamic(this, &ULobbyWidgetBase::OnSessionUpdated);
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
	GetWorld()->ServerTravel(TEXT("/Game/Maps/StartRoomMap"));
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

void ULobbyWidgetBase::OnSessionUpdated(const TArray<FString>& PlayerNicknames, const FString& HostIP)
{
	UE_LOG(LogTemp, Log, TEXT("LobbyWidget: 세션 정보 업데이트 수신. UI 새로고침."));

	// 1. 기존 목록을 모두 지웁니다.
	ClearPlayerList();

	// 2. 새로 받은 닉네임 목록으로 리스트를 다시 채웁니다.
	for (const FString& Nickname : PlayerNicknames)
	{
		AddPlayerList(Nickname);
	}

	// 3. 호스트 IP 주소 텍스트를 업데이트합니다.
	if (IpAddressTextBlock)
	{
		IpAddressTextBlock->SetText(FText::FromString(HostIP));
	}
}
