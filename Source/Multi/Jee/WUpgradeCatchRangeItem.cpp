// Fill out your copyright notice in the Description page of Project Settings.


#include "WUpgradeCatchRangeItem.h"

AWUpgradeCatchRangeItem::AWUpgradeCatchRangeItem()
{
	FString Name = "CatchRangeItem";
	float Price = 2000.f;

}

void AWUpgradeCatchRangeItem::ApplyEffect(AWCharacter* TargetCharacter)
{
	if (!UseComp || !UseComp->canUse)
	{
		UE_LOG(LogTemp, Warning, TEXT("Item %s cannot be used yet."), *GetName());
		return;
	}

	if (!TargetCharacter)
	{
		UE_LOG(LogTemp, Warning, TEXT("Invalid target character."));
		return;
	}

	if (!HasAuthority())
	{
		UE_LOG(LogTemp, Warning, TEXT("Only server can apply item effects."));
		return;
	}

	AWPlayerState* PS = TargetCharacter->GetPlayerState<AWPlayerState>();
	if (!PS)
	{
		UE_LOG(LogTemp, Warning, TEXT("PlayerState not found."));
		return;
	}

	// 스탯 증가 처리
	PS->Stat.CatchRange += 100.0f;
	PS->CurStat.CurCatchRange += 100.0f;

	UE_LOG(LogTemp, Log, TEXT("[UpgradeHPItem] %s's HP increased to %.1f"), *TargetCharacter->GetName(), PS->Stat.HP);

	// 아이템 소모 처리
	UseComp->canUse = false;
	Destroy(); // or SetActorHiddenInGame(true) etc.
}
