// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "StaminaWidget.generated.h"

/**
 * 
 */
UCLASS()
class MULTI_API UStaminaWidget : public UUserWidget
{
	GENERATED_BODY()
	
public:
	UFUNCTION(BlueprintCallable)
	void SetCurStamina(float CurStamina);
	UFUNCTION(BlueprintCallable)
	void SetMaxStamina(float MaxStamina);

public:
	UPROPERTY(meta = (BindWidget))
	class UTextBlock* CurStaminaText;
	UPROPERTY(meta = (BindWidget))
	class UTextBlock* MaxStaminaText;

	
};
