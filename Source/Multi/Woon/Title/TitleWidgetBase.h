// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "TitleWidgetBase.generated.h"

class UEditableTextBox;
class UButton;
class UBorder;
/**
 * 
 */
UCLASS()
class MULTI_API UTitleWidgetBase : public UUserWidget
{
	GENERATED_BODY()
public:
	UPROPERTY(meta = (BindWidgetOptional), VisibleAnywhere, BlueprintReadOnly, Category = "UI")
	TObjectPtr<UButton> HostButton;

	UPROPERTY(meta = (BindWidgetOptional), VisibleAnywhere, BlueprintReadOnly, Category = "UI")
	TObjectPtr<UButton> JoinButton;

	UPROPERTY(meta = (BindWidgetOptional), VisibleAnywhere, BlueprintReadOnly, Category = "UI")
	TObjectPtr<UButton> SingleButton;

	UPROPERTY(meta = (BindWidgetOptional), VisibleAnywhere, BlueprintReadOnly, Category = "UI")
	TObjectPtr<UButton> TutorialButton;

	UPROPERTY(meta = (BindWidgetOptional), VisibleAnywhere, BlueprintReadOnly, Category = "UI")
	TObjectPtr<UButton> SettingButton;

	UPROPERTY(meta = (BindWidgetOptional), VisibleAnywhere, BlueprintReadOnly, Category = "UI")
	TObjectPtr<UButton> QuitButton;

	UPROPERTY(meta = (BindWidgetOptional), VisibleAnywhere, BlueprintReadOnly, Category = "UI")
	TObjectPtr<UEditableTextBox> NicknameTextBox;

	UPROPERTY(meta = (BindWidgetOptional), VisibleAnywhere, BlueprintReadOnly, Category = "UI")
	TObjectPtr<UEditableTextBox> IpAddressTextBox;

	UPROPERTY(meta = (BindWidgetOptional), VisibleAnywhere, BlueprintReadOnly, Category = "UI")
	TObjectPtr<UButton> NicknameConfirmButton;

	UPROPERTY(meta = (BindWidgetOptional), VisibleAnywhere, BlueprintReadOnly, Category = "UI")
	TObjectPtr<UButton> NicknameCancelButton;

	UPROPERTY(meta = (BindWidgetOptional), VisibleAnywhere, BlueprintReadOnly, Category = "UI")
	TObjectPtr<UBorder> SetNickNameBorder;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Data")
	uint8 bIsHostFlag : 1 = false;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Data")
	FString IpAddress;

	virtual void NativeConstruct() override;

	UFUNCTION()
	void HostGame();

	UFUNCTION()
	void JoinGame();

	UFUNCTION()
	void SinglePlayer();

	UFUNCTION()
	void Tutorial();
	
	UFUNCTION()
	void Settings();
	
	UFUNCTION()
	void QuitGame();

	UFUNCTION()
	void NicknameConfirm();

	UFUNCTION()
	void NicknameCancel();

	UFUNCTION()
	void OnCreateSessionSuccess();

	UFUNCTION()
	void OnCreateSessionFailure(const FString& ErrorMessage);
};
