// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "LobbyPlayerController.generated.h"

class ULobbyWidgetBase;
/**
 * 
 */
UCLASS()
class MULTI_API ALobbyPlayerController : public APlayerController
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "UI")
	TSubclassOf<ULobbyWidgetBase> LobbyWidgetClass;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "UI")
	UUserWidget* LobbyWidgetInstance;

	virtual void BeginPlay() override;

	UFUNCTION(Server, Reliable)
	void C2S_SetUserNickname(const FString& Nickname);
	void C2S_SetUserNickname_Implementation(const FString& Nickname);

	UFUNCTION(Server, Reliable)
	void C2S_GetIp();
	void C2S_GetIp_Implementation();
};
