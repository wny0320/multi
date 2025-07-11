// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "PlayerMoneyWidget.generated.h"

/**
 * 
 */
UCLASS()
class MULTI_API UPlayerMoneyWidget : public UUserWidget
{
	GENERATED_BODY()
public:
	UFUNCTION(BlueprintCallable)
	void SetPlayerMoney(float PlayerMoney);

public:
	UPROPERTY(meta = (BindWidget))
	class UTextBlock* PlayerMoneyText;
};
