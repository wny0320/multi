// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "HPWidget.generated.h"

/**
 * 
 */
UCLASS()
class MULTI_API UHPWidget : public UUserWidget
{
	GENERATED_BODY()
	
public:
	UFUNCTION(BlueprintCallable)
	void SetCurHP(float CurrentHP);

	UFUNCTION(BlueprintCallable)
	void SetMaxHP(float MaxHP);

public:
	UPROPERTY(meta = (BindWidget))
	class UTextBlock* CurHPText;

	UPROPERTY(meta = (BindWidget))
	class UTextBlock* MaxHPText;


};
