// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Components/PanelWidget.h"
#include "HPWidget.h"
#include "StaminaWidget.h"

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

public:
	UFUNCTION()
	void NativeConstruct();
};
