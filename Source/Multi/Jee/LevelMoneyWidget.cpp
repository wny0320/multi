// Fill out your copyright notice in the Description page of Project Settings.


#include "LevelMoneyWidget.h"
#include "Components/TextBlock.h"

void ULevelMoneyWidget::SetCurLevelMoney(float CurrentLevelMoney)
{
	if (CurLevelMoneyText)
	{
		CurLevelMoneyText->SetText(FText::FromString(FString::Printf(TEXT("%.0f"), CurrentLevelMoney)));
	}
}

void ULevelMoneyWidget::SetMaxLevelMoney(float MaxLevelMoney)
{
	if (MaxLevelMoney)
	{
		MaxLevelMoneyText->SetText(FText::FromString(FString::Printf(TEXT("%.0f"), MaxLevelMoney)));
	}
}
