// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "LevelMoneyWidget.generated.h"

/**
 * 
 */
UCLASS()
class MULTI_API ULevelMoneyWidget : public UUserWidget
{
	GENERATED_BODY()
	
public:
	UFUNCTION(BlueprintCallable)
	void SetCurLevelMoney(float CurrentLevelMoney);

	UFUNCTION(BlueprintCallable)
	void SetMaxLevelMoney(float MaxLevelMoney);

public:
	UPROPERTY(meta = (BindWidget))
	class UTextBlock* CurLevelMoneyText;

	UPROPERTY(meta = (BindWidget))
	class UTextBlock* MaxLevelMoneyText;
};
