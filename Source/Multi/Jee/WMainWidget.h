// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Components/PanelWidget.h"
#include "HPWidget.h"
#include "StaminaWidget.h"
#include "LevelMoneyWidget.h"
#include "PlayerMoneyWidget.h"

#include "WMainWidget.generated.h"

/**
 * 
 */
UCLASS()
class MULTI_API UWMainWidget : public UUserWidget
{
	GENERATED_BODY()
	
public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Widgets")
	TSubclassOf<UHPWidget> HPWidget;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Widgets")
	UHPWidget* HPWidgetInstance;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Widgets")
	TSubclassOf<UStaminaWidget> StaminaWidget;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Widgets")
	UStaminaWidget* StaminaWidgetInstance;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Widgets")
	TSubclassOf<ULevelMoneyWidget> LevelMoneyWidget;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Widgets")
	ULevelMoneyWidget* LevelMoneyWidgetInstance;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Widgets")
	TSubclassOf<UPlayerMoneyWidget> PlayerMoneyWidget;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Widgets")
	UPlayerMoneyWidget* PlayerMoneyWidgetInstance;

public:
	UFUNCTION()
	void NativeConstruct();
};
