// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "WShopItemBase.h"
#include "WUpgradeHPItem.generated.h"

/**
 * 
 */
UCLASS()
class MULTI_API AWUpgradeHPItem : public AWShopItemBase
{
	GENERATED_BODY()

public:
	AWUpgradeHPItem();


	virtual void ApplyEffect(AWCharacter* TargetCharacter) override;
};
