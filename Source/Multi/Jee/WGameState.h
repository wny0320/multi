// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameStateBase.h"
#include "WGameState.generated.h"

/**
 * 
 */
UCLASS()
class MULTI_API AWGameState : public AGameStateBase
{
	GENERATED_BODY()

public:
	AWGameState();

public:
    UPROPERTY(EditAnywhere, Category = "MapMoney", BlueprintReadWrite, Replicated)
    float CurMoney;

    UPROPERTY(EditAnywhere, Category = "MapMoney", BlueprintReadWrite, Replicated)
    float Money;

public:

    void InitializeLevelMoney();

    void AddExtractedMoney(int32 ItemPrice);

    UFUNCTION(BlueprintCallable)
    void HandlePhaseEnd();

    virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
};
