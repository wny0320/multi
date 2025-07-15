// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Blueprint/IUserObjectListEntry.h"
#include "LobbyPlayerListWidget.generated.h"

class UTextBlock;

/**
 * 
 */
UCLASS()
class MULTI_API ULobbyPlayerListWidget : public UUserWidget, public IUserObjectListEntry
{
	GENERATED_BODY()
public:
	UPROPERTY(meta = (BindWidgetOptional), VisibleAnywhere, BlueprintReadOnly, Category = "UI")
	TObjectPtr<UTextBlock> NicknameTextBlock;
	
	virtual void NativeOnListItemObjectSet(UObject* ListItemObject) override;
};
