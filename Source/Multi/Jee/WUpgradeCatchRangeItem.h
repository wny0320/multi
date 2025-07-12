// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "WShopItemBase.h"
#include "WUpgradeCatchRangeItem.generated.h"

/**
 * 
 */
UCLASS()
class MULTI_API AWUpgradeCatchRangeItem : public AWShopItemBase
{
	GENERATED_BODY()

public:
	AWUpgradeCatchRangeItem();

	virtual void ApplyEffect(AWCharacter* TargetCharacter) override;
};
