// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameStateBase.h"
#include "LobbyGameState.generated.h"

/**
 * 
 */
UCLASS()
class MULTI_API ALobbyGameState : public AGameStateBase
{
	GENERATED_BODY()
public:
	UPROPERTY(ReplicatedUsing = OnRep_PlayerListChanged, VisibleAnywhere, BlueprintReadOnly, Category = "Data")
	TArray<FString> PlayerNicknameArray;

	UFUNCTION(Server, Reliable)
	void AddPlayerList(const FString& InNickname);
	void AddPlayerList_Implementation(const FString& InNickname);

	UFUNCTION()
	void OnRep_PlayerListChanged();

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
};
