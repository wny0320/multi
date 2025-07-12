// Fill out your copyright notice in the Description page of Project Settings.


#include "WHealBoxItem.h"

AWHealBoxItem::AWHealBoxItem()
{
	FString Name = "HealBox";
	float Price = 3000.f;
}

void AWHealBoxItem::ApplyEffect(AWCharacter* TargetCharacter)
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


	if (PS->CurStat.CurHP >= PS->Stat.HP)
		return;

	if (PS->CurStat.CurHP < PS->Stat.HP && PS->CurStat.CurHP > 0)
	{
		float NewHP = FMath::Clamp(PS->CurStat.CurHP + HealAmount, 0.0f, PS->Stat.HP);
		if (PS->CurStat.CurHP != NewHP)
		{
			PS->CurStat.CurHP = NewHP;
		}
	}


	UseComp->canUse = false;
	Destroy();
}
