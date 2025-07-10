// Fill out your copyright notice in the Description page of Project Settings.


#include "WGameModeBase.h"
#include "WPlayerController.h"
#include "WPlayerState.h"
#include "WGameState.h"
#include "WGameInstance.h"

AWGameModeBase::AWGameModeBase()
{
	DefaultPawnClass = AWCharacter::StaticClass();
	PlayerControllerClass = AWPlayerController::StaticClass();
	PlayerStateClass = AWPlayerState::StaticClass();
}

void AWGameModeBase::StartPlay()
{
	Super::StartPlay();

	if (AWGameState* GS = GetGameState<AWGameState>())
	{
		GS->InitializeLevelMoney();
	}
}

void AWGameModeBase::EndPhase()
{
	AWGameState* GS = GetGameState<AWGameState>();
	if (GS)
	{
		GS->HandlePhaseEnd();
	}
}
