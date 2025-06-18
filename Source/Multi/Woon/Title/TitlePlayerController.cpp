// Fill out your copyright notice in the Description page of Project Settings.


#include "TitlePlayerController.h"
#include "TitleWidgetBase.h"

void ATitlePlayerController::OnPossess(APawn* aPawn)
{
	Super::OnPossess(aPawn);

	if (IsValid(TitleWidgetClass))
	{
		TitleWidgetInstance = CreateWidget(this, TitleWidgetClass, TEXT("TitleWidget"));
		if (IsValid(TitleWidgetInstance))
		{
			TitleWidgetInstance->AddToViewport();
			SetInputMode(FInputModeUIOnly());
			bShowMouseCursor = true;
		}
	}
}
