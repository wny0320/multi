// Fill out your copyright notice in the Description page of Project Settings.


#include "TitlePlayerController.h"
#include "TitleWidgetBase.h"
#include "../MyGameInstance.h"
#include "../ErrorWidgetBase.h"

void ATitlePlayerController::BeginPlay()
{
	Super::BeginPlay();

	if (IsValid(TitleWidgetClass))
	{
		TitleWidgetInstance = CreateWidget(this, TitleWidgetClass, TEXT("TitleWidget"));
		if (IsValid(TitleWidgetInstance))
		{
			TitleWidgetInstance->AddToViewport();
			SetInputMode(FInputModeUIOnly());
			bShowMouseCursor = true;
		}
		UMyGameInstance* GI = GetGameInstance<UMyGameInstance>();
		if (GI && GI->bIsNetworkError)
		{
			//Local pointer Var is danger
			//Because Garbage Collector Targeted this Var
			//It is possible that Widget be deleted immediatly
			//UUserWidget* ErrorWidgetInstance = CreateWidget(this, GI->ErrorWidgetClass, TEXT("ErrorWidgetClass"));
			if (GI->ErrorWidgetClass)
			{
				ErrorWidgetInstance = CreateWidget(this, GI->ErrorWidgetClass, TEXT("ErrorWidgetClass"));
				ErrorWidgetInstance->AddToViewport(100);
				Cast<UErrorWidgetBase>(ErrorWidgetInstance)->SetErrorText(GI->LastErrorMessage);

				GI->bIsNetworkError = false;
				GI->LastErrorMessage.Empty();
			}
		}
	}
}
