// Fill out your copyright notice in the Description page of Project Settings.


#include "LobbyGameMode.h"
#include "LobbyPlayerState.h"
#include "GameFramework/GameState.h"
#include "LobbyGameState.h"
#include "Kismet/GameplayStatics.h"
#include "LobbyPlayerState.h"
#include "../MyGameInstance.h"

void ALobbyGameMode::PreLogin(const FString& Options, const FString& Address, const FUniqueNetIdRepl& UniqueId, FString& ErrorMessage)
{
	Super::PreLogin(Options, Address, UniqueId, ErrorMessage);
}

APlayerController* ALobbyGameMode::Login(UPlayer* NewPlayer, ENetRole InRemoteRole, const FString& Portal,
	const FString& Options, const FUniqueNetIdRepl& UniqueId, FString& ErrorMessage)
{
	//Super::Login(NewPlayer, InRemoteRole, Portal, Options, UniqueId, ErrorMessage);
	return Super::Login(NewPlayer, InRemoteRole, Portal, Options, UniqueId, ErrorMessage);
}

void ALobbyGameMode::PostLogin(APlayerController* NewPlayer)
{
	Super::PostLogin(NewPlayer);
	FString Nickname = Cast<ALobbyPlayerState>(NewPlayer->PlayerState)->UserNickname;
	ALobbyGameState* GS = Cast<ALobbyGameState>(GameState);
	GS->AddPlayerList(Nickname);
}


