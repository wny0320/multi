// Fill out your copyright notice in the Description page of Project Settings.


#include "WGameInstance.h"
#include "WPlayerState.h"
#include "WPlayerController.h"

UWGameInstance::UWGameInstance()
{
}

void UWGameInstance::AddMoney(float Amount)
{
	PlayerMoney += Amount;
	UE_LOG(LogTemp, Warning, TEXT("AddMoney called: +%.0f | Total PlayerMoney: %.0f"), Amount, PlayerMoney);
}
