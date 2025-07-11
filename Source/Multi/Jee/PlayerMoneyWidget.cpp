// Fill out your copyright notice in the Description page of Project Settings.


#include "PlayerMoneyWidget.h"
#include "Components/TextBlock.h"

void UPlayerMoneyWidget::SetPlayerMoney(float PlayerMoney)
{
	if (PlayerMoneyText)
	{
		PlayerMoneyText->SetText(FText::FromString(FString::Printf(TEXT("%f"), PlayerMoney)));
	}
}
