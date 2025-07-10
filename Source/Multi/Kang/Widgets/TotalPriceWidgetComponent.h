// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/WidgetComponent.h"
#include "TotalPriceWidgetComponent.generated.h"

class UTotalPriceWidget;
/**
 * 
 */
UCLASS()
class MULTI_API UTotalPriceWidgetComponent : public UWidgetComponent
{
	GENERATED_BODY()
public:
	virtual void BeginPlay() override;

	UFUNCTION(BlueprintCallable, Category = "UI")
	void SetTotalPrice(float Price);

	UFUNCTION(BlueprintCallable, Category = "UI")
	void AddTotalPrice(float Price);

	UFUNCTION(BlueprintCallable, Category = "UI")
	void SubTotalPrice(float Price);

	UPROPERTY(EditAnywhere, Category = "UI", BlueprintReadWrite)
	TObjectPtr<UTotalPriceWidget> TotalPriceWidget;
	
};
