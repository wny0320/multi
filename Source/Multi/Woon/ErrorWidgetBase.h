// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "ErrorWidgetBase.generated.h"

class UTextBlock;
class UButton;

/**
 * 
 */
UCLASS()
class MULTI_API UErrorWidgetBase : public UUserWidget
{
	GENERATED_BODY()
public:
	UPROPERTY(meta = (BindWidgetOptional), VisibleAnywhere, BlueprintReadOnly, Category = "UI")
	TObjectPtr<UButton> ErrorConfirmButton;

	UPROPERTY(meta = (BindWidgetOptional), VisibleAnywhere, BlueprintReadOnly, Category = "UI")
	TObjectPtr<UTextBlock> ErrorText;

	UFUNCTION()
	void ErrorConfirmFunc();

	UFUNCTION()
	void SetErrorText(const FString& ErrorMessage);

	virtual void NativeConstruct() override;
};
