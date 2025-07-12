// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "WShopItemBase.h"
#include "WUpgradeStaminaItem.generated.h"

/**
 * 
 */
UCLASS()
class MULTI_API AWUpgradeStaminaItem : public AWShopItemBase
{
	GENERATED_BODY()
	
public:
	AWUpgradeStaminaItem();

	virtual void ApplyEffect(AWCharacter* TargetCharacter) override;
};
