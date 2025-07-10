// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "TotalPriceWidget.generated.h"

class UTextBlock;
/**
 * 
 */
UCLASS()
class MULTI_API UTotalPriceWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	virtual void NativeConstruct() override;

	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;

	UFUNCTION(BlueprintCallable, Category = "CustomFunction")
	void InitTotalPrice();

	UFUNCTION(BlueprintCallable, Category = "CustomFunction")
	void SetTotalPrice(float Price);

	UFUNCTION(BlueprintCallable, Category = "CustomFunction")
	void AddTotalPrice(float Price);

	UFUNCTION(BlueprintCallable, Category = "CustomFunction")
	void SubTotalPrice(float Price);

	UFUNCTION(BlueprintCallable, Category = "CustomFunction")
	void UpdateTotalPriceText();

	UPROPERTY(EditAnywhere, Category = "UpdateLogic", BlueprintReadWrite)
	bool IsUpdateByTick = false;

protected:
	UPROPERTY(meta = (BindWidgetOptional), VisibleAnywhere, Category = "UI", BlueprintReadOnly)
	TObjectPtr<UTextBlock> TotalPriceText;

	UPROPERTY(VisibleAnywhere, Category = "Data", BlueprintReadOnly)
	float TotalPrice;
};
