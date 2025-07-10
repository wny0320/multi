// Fill out your copyright notice in the Description page of Project Settings.


#include "TotalPriceWidgetComponent.h"
#include "TotalPriceWidget.h"

void UTotalPriceWidgetComponent::BeginPlay()
{
	Super::BeginPlay();

    if (GetWidget())
    {
        TotalPriceWidget = Cast<UTotalPriceWidget>(GetWidget());
    }
	
}

void UTotalPriceWidgetComponent::SetTotalPrice(float Price)
{
    if (TotalPriceWidget)
    {
        TotalPriceWidget->SetTotalPrice(Price);
    }
}

void UTotalPriceWidgetComponent::AddTotalPrice(float Price)
{
    if (TotalPriceWidget)
    {
        TotalPriceWidget->AddTotalPrice(Price);
    }
}

void UTotalPriceWidgetComponent::SubTotalPrice(float Price)
{
    if (TotalPriceWidget)
    {
        TotalPriceWidget->SubTotalPrice(Price);
    }
}


