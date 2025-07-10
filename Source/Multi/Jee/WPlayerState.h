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

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Stat", Replicated)
    FST_PlayerStat Stat;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Stat", Replicated)
    FST_PlayerCurStat CurStat;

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

    virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
};
