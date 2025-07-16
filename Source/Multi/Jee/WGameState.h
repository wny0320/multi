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
    UPROPERTY(EditAnywhere, Category = "MapMoney", BlueprintReadWrite, ReplicatedUsing = OnRep_CurMoney)
    float CurMoney;

    UPROPERTY(EditAnywhere, Category = "MapMoney", BlueprintReadWrite, ReplicatedUsing = OnRep_Money)
    float Money;

    UPROPERTY(EditAnywhere, Category = "GameCondition", BlueprintReadWrite)
    bool IsWin;


public:
    UFUNCTION()
    void OnRep_Money();

    UFUNCTION()
    void OnRep_CurMoney();

    void InitializeLevelMoney();

    void AddExtractedMoney(int32 ItemPrice);

    UFUNCTION(BlueprintCallable)
    void HandlePhaseEnd();

    UFUNCTION(BlueprintImplementableEvent)
    void EventGameClear();

    UFUNCTION(BlueprintCallable)
    void CheckGameEnd();

    virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
};
