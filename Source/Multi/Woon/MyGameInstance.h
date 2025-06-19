// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/GameInstance.h"
#include "Engine/Engine.h"
#include "MyGameInstance.generated.h"

/**
 * 
 */
UCLASS()
class MULTI_API UMyGameInstance : public UGameInstance
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Data")
	FString UserNickname;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Data")
	FString LastErrorMessage;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Data")
	uint8 bIsNetworkError : 1;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "UI")
	TSubclassOf<UUserWidget> ErrorWidgetClass;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "UI")
	UUserWidget* ErrorWidgetInstance;
	

	UFUNCTION()
	void SetUserNickname(FString Nickname);

	UFUNCTION()
	FString GetUserNickname();

	UFUNCTION()
	void OnNetworkFailureHandler(UWorld* World, UNetDriver* NetDriver, ENetworkFailure::Type FailtureType, const FString& ErrorMessage);

	virtual void Init() override;
};
