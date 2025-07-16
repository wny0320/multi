// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "WGameModeBase.generated.h"

/**
 * 
 */
UCLASS()
class MULTI_API AWGameModeBase : public AGameModeBase
{
	GENERATED_BODY()

public:

	AWGameModeBase();

public:

	void StartPlay();

	UFUNCTION()
	void EndPhase();

	UFUNCTION(BlueprintCallable)
	void ExcuteCommand(FText const& ReceivedCommand);

	UFUNCTION(BlueprintImplementableEvent)
	void ChangeMap(FName const& MapName);

	UFUNCTION(BlueprintImplementableEvent)
	void SpaceShipAlarm();

	UFUNCTION(BlueprintImplementableEvent)
	void SendText();
};
