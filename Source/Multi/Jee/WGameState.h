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
    UPROPERTY(EditAnywhere, Category = "MapMoney", BlueprintReadWrite, ReplicatedUsing = OnRep_Money)
    float CurMoney;

    UPROPERTY(EditAnywhere, Category = "MapMoney", BlueprintReadWrite, ReplicatedUsing = OnRep_CurMoney)
    float Money;


public:
    UFUNCTION()
    void OnRep_Money();

    UFUNCTION()
    void OnRep_CurMoney();

    void InitializeLevelMoney();

    void AddExtractedMoney(int32 ItemPrice);

    UFUNCTION(BlueprintCallable)
    void HandlePhaseEnd();

    virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
};
