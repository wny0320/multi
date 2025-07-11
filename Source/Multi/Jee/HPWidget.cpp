// Fill out your copyright notice in the Description page of Project Settings.


#include "HPWidget.h"
#include "Components/TextBlock.h"

void UHPWidget::SetCurHP(float CurrentHP)
{
	if (CurHPText)
	{
		CurHPText->SetText(FText::FromString(FString::Printf(TEXT("%.0f"), CurrentHP)));
	}
}

void UHPWidget::SetMaxHP(float MaxHP)
{
	if (MaxHPText)
	{
		MaxHPText->SetText(FText::FromString(FString::Printf(TEXT("%.0f"), MaxHP)));
	}
}
