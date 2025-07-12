// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "WShopItemBase.h"
#include "WHealBoxItem.generated.h"

/**
 * 
 */
UCLASS()
class MULTI_API AWHealBoxItem : public AWShopItemBase
{
	GENERATED_BODY()

public:
	float HealAmount = 50.f;

	AWHealBoxItem();

	virtual void ApplyEffect(AWCharacter* TargetCharacter) override;
};
