// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerState.h"
#include "Engine/DataTable.h"
#include "ST_PlayerStat.h"
#include "ST_PlayerCurStat.h"
#include "Net/UnrealNetwork.h"
#include "WPlayerState.generated.h"

/**
 * 
 */
UCLASS()
class MULTI_API AWPlayerState : public APlayerState
{
	GENERATED_BODY()
	
public:
	AWPlayerState();
    
protected:
    virtual void BeginPlay() override;

public:
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Stat", Replicated)
    UDataTable* PlayerStatTable;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stat", ReplicatedUsing = OnRep_Stat)
    FST_PlayerStat Stat;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stat", ReplicatedUsing = OnRep_CurStat)
    FST_PlayerCurStat CurStat;

    UPROPERTY()
    class UWMainWidget* MainWidgetRef;

public: 
    UFUNCTION(BlueprintCallable, Category = "Stat")
    void IncreaseHP(float Amount);

    UFUNCTION(BlueprintCallable, Category = "Stat")
    void DecreaseHP(float Amount);

    UFUNCTION(BlueprintCallable, Category = "Stat")
    void IncreaseStamina(float Amount);

    UFUNCTION(BlueprintCallable, Category = "Stat")
    void DecreaseStamina(float Amount);

    UFUNCTION(Server, Reliable)
    void Server_AdjustCatchRange(float Delta);

    UFUNCTION()
    void OnRep_CurStat();
    UFUNCTION()
    void OnRep_Stat();

    virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;


    UPROPERTY(ReplicatedUsing = OnRep_PlayerMoney, BlueprintReadOnly, Category = "Money")
    float PlayerMoney = 10000.0f;

    UFUNCTION(Server, Reliable, BlueprintCallable)
    void Server_DecreaseMoney(float Amount);

    UFUNCTION()
    void OnRep_PlayerMoney();

    // Getter
    UFUNCTION(BlueprintCallable)
    float GetPlayerMoney() const { return PlayerMoney; }
};
