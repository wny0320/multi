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

void AWGameModeBase::ExcuteCommand(FText const& ReceivedCommand)
{

	FString Trimmed = ReceivedCommand.ToString().RightChop(4).TrimStartAndEnd();
	TArray<FString> Tokens;
	Trimmed.ParseIntoArrayWS(Tokens);

	if (Tokens.Num() == 0)
	{
		UE_LOG(LogTemp, Warning, TEXT("Invalid command"));
		return;
	}

	FString Command = Tokens[0].ToLower();
	if (Command == "map" && Tokens.Num() == 1)
	{
		SendText();
	}
	else if (Command == "map" && Tokens.Num() >= 2)
	{
		FString MapArg = Tokens[1].ToLower();
		ChangeMap(FName(*MapArg));
	}
	else if (Command == "alarm")
	{
		SpaceShipAlarm();
	}

}
