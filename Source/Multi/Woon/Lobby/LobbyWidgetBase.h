// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "LobbyWidgetBase.generated.h"

class UButton;
class UListView;
class ULobbyPlayerListWidget;
class UTextBlock;
/**
 * 
 */
UCLASS()
class MULTI_API ULobbyWidgetBase : public UUserWidget
{
	GENERATED_BODY()
public:
	UPROPERTY(meta = (BindWidgetOptional), VisibleAnywhere, BlueprintReadOnly, Category = "UI")
	TObjectPtr<UButton> LeaveButton;

	UPROPERTY(meta = (BindWidgetOptional), VisibleAnywhere, BlueprintReadOnly, Category = "UI")
	TObjectPtr<UButton> SettingsButton;

	UPROPERTY(meta = (BindWidgetOptional), VisibleAnywhere, BlueprintReadOnly, Category = "UI")
	TObjectPtr<UButton> StartGameButton;

	UPROPERTY(meta = (BindWidgetOptional), VisibleAnywhere, BlueprintReadOnly, Category = "UI")
	TObjectPtr<UListView> PlayerListView;

	UPROPERTY(meta = (BindWidgetOptional), VisibleAnywhere, BlueprintReadOnly, Category = "UI")
	TObjectPtr<UTextBlock> IpAddressTextBlock;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "UI")
	TSubclassOf<UUserWidget> ListDataClass;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "UI")
	TArray<UUserWidget*> WidgetArray;

	virtual void NativeConstruct() override;

	UFUNCTION()
	void LeaveGame();

	UFUNCTION()
	void SettingGame();

	UFUNCTION()
	void StartGame();

	UFUNCTION()
	void AddPlayerList(FString InNickname);

	UFUNCTION()
	void ClearPlayerList();

	UFUNCTION()
	void OnSessionUpdated(const TArray<FString>& PlayerNicknames, const FString& HostIP);
};
