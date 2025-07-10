// Fill out your copyright notice in the Description page of Project Settings.


#include "TotalPriceWidget.h"
#include "Components/TextBlock.h"

void UTotalPriceWidget::NativeConstruct()
{
	Super::NativeConstruct();

	InitTotalPrice();
}

void UTotalPriceWidget::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);

	if (IsUpdateByTick == true)
	{
		UpdateTotalPriceText();
	}
}

void UTotalPriceWidget::InitTotalPrice()
{
	TotalPrice = 0.0f;

	if (IsUpdateByTick == false)
	{
		UpdateTotalPriceText();
	}
}

void UTotalPriceWidget::SetTotalPrice(float Price)
{
	TotalPrice = Price;

	if (IsUpdateByTick == false)
	{
		UpdateTotalPriceText();
	}
}

void UTotalPriceWidget::AddTotalPrice(float Price)
{
	TotalPrice += Price;

	if (IsUpdateByTick == false)
	{
		UpdateTotalPriceText();
	}
}

void UTotalPriceWidget::SubTotalPrice(float Price)
{
	TotalPrice -= Price;

	if (IsUpdateByTick == false)
	{
		UpdateTotalPriceText();
	}
}

void UTotalPriceWidget::UpdateTotalPriceText()
{
	if (TotalPriceText)
	{
		TotalPriceText->SetText(FText::AsNumber(TotalPrice));
	}
}
