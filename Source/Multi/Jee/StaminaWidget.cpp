// Fill out your copyright notice in the Description page of Project Settings.


#include "StaminaWidget.h"
#include "Components/TextBlock.h"

void UStaminaWidget::SetCurStamina(float CurStamina)
{
	if (CurStaminaText)
	{
		CurStaminaText->SetText(FText::FromString(FString::Printf(TEXT("%.0f"), CurStamina)));
	}
}

void UStaminaWidget::SetMaxStamina(float MaxStamina)
{
	if (MaxStaminaText)
	{
		MaxStaminaText->SetText(FText::FromString(FString::Printf(TEXT("%.0f"), MaxStamina)));
	}
}
