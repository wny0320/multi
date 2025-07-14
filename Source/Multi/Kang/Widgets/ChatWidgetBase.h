// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "ChatWidgetBase.generated.h"

/**
 *	
 */
class UTextBlock;
class UEditableTextBox;
class UScrollBox;
class UButton;
class UHorizontalBox;

USTRUCT()
struct FTypingLine
{
	GENERATED_BODY()

	UPROPERTY()
	UTextBlock* TextBlock;

	UPROPERTY()
	FString FullText;

	int32 CurrentIndex = 0;
};


UCLASS()
class  MULTI_API UChatWidgetBase : public UUserWidget
{
	GENERATED_BODY()
	
public:

	UPROPERTY(meta = (BindWidgetOptional), VisibleAnywhere, Category = "UI", BlueprintReadOnly)
	TObjectPtr<UScrollBox> ChatScroll;

	UPROPERTY(meta = (BindWidgetOptional), VisibleAnywhere, Category = "UI", BlueprintReadOnly)
	TObjectPtr<UEditableTextBox> ChatInput;

	UPROPERTY(meta = (BindWidgetOptional), VisibleAnywhere, Category = "UI", BlueprintReadOnly)
	TObjectPtr<UHorizontalBox> InputLine;

	UPROPERTY(meta = (BindWidgetOptional), VisibleAnywhere, Category = "UI", BlueprintReadOnly)
	TObjectPtr<UTextBlock> CursorText;

	UPROPERTY(meta = (BindWidgetOptional), VisibleAnywhere, Category = "UI", BlueprintReadOnly)
	TObjectPtr<UTextBlock> UserInputText;

	virtual void NativeConstruct() override;

	void ToggleCursor();

	UFUNCTION()
	void OnChangedEvent(const FText& Text);

	UFUNCTION()
	void OnCommittedEvent(const FText& Text, ETextCommit::Type CommitMethod);

	void AddMessage(const FText& Text);

	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;

	/*UFUNCTION()
	void OnDialogUpdated();*/

	UFUNCTION(BlueprintCallable)
	void StartTypingEffect(const FString& InText);
private:
	/*UPROPERTY()
	class UDialogManagerGISubsystem* DialogSubsystem;*/

	UFont* ConsoleFont;

	FSlateFontInfo ConsoleFontInfo;

	FTimerHandle CursorTimerHandle;

	void UpdateTypingEffect();

	FString Prompt = "C:>";

	FString PureUserInput = TEXT("");

	UPROPERTY()
	TArray<FTypingLine> TypingQueue;
	FString FullTypingText;
	FString CurrentTypingText;
	int32 CurrentTypingIndex = 0;
	FTimerHandle TypingTimerHandle;

};
