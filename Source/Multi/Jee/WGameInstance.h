// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/GameInstance.h"
#include "WGameInstance.generated.h"

/**
 * 
 */
UCLASS()
class MULTI_API UWGameInstance : public UGameInstance
{
	GENERATED_BODY()

public:
	UWGameInstance();

public:
	UPROPERTY(EditAnywhere, Category = "PlayerMoney", BlueprintReadOnly)
	float PlayerMoney = 10000;

	UFUNCTION(BlueprintCallable)
	void AddMoney(float Amount);
	
	//UFUNCTION(BlueprintCallable)
	//float GetMoney() const { return PlayerMoney; }

	//UFUNCTION(BlueprintCallable)
	//void DecreaseMoney(float Amount) { PlayerMoney -= Amount; }


};
