// Fill out your copyright notice in the Description page of Project Settings.


#include "ErrorWidgetBase.h"
#include "Components/TextBlock.h"
#include "Components/Button.h"
#include "Title/TitlePlayerController.h"

void UErrorWidgetBase::ErrorConfirmFunc()
{
	Cast<ATitlePlayerController>(GetOwningPlayer())->ErrorWidgetInstance = nullptr;
	RemoveFromParent();
}

void UErrorWidgetBase::SetErrorText(const FString& ErrorMessage)
{
	ErrorText->SetText(FText::FromString(ErrorMessage));
}

void UErrorWidgetBase::NativeConstruct()
{
	Super::NativeConstruct();

	ErrorConfirmButton->OnClicked.AddDynamic(this, &UErrorWidgetBase::ErrorConfirmFunc);
}
