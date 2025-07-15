// Fill out your copyright notice in the Description page of Project Settings.


#include "WPlayerState.h"
#include "Net/UnrealNetwork.h"
#include "WMainWidget.h"

AWPlayerState::AWPlayerState()
{

}

void AWPlayerState::BeginPlay()
{
    Super::BeginPlay();

    static const FString RowName = TEXT("Player");
    if (PlayerStatTable)
    {
        FST_PlayerStat* FoundRow = PlayerStatTable->FindRow<FST_PlayerStat>(*RowName, TEXT("Player"));
        if (FoundRow)
        {
            Stat = *FoundRow;
            CurStat.Stat = *FoundRow;
            CurStat.CurHP = Stat.HP;
            CurStat.CurStamina = Stat.Stamina;

        }
    }
}

void AWPlayerState::IncreaseHP(float Amount)
{
    AController* OwnerController = Cast<AController>(GetOwner());
    if (!OwnerController || !OwnerController->IsLocalController())
    {
        return;
    }

    if (Amount <= 0.0f) return;

    if (CurStat.CurHP >= Stat.HP)
        return;

    float NewHP = FMath::Clamp(CurStat.CurHP + Amount, 0.0f, Stat.HP);
    if (CurStat.CurHP != NewHP)
    {
        CurStat.CurHP = NewHP;
        OnRep_CurStat();
    }
}

void AWPlayerState::DecreaseHP(float Amount)
{
    AController* OwnerController = Cast<AController>(GetOwner());
    if (!OwnerController || !OwnerController->IsLocalController())
    {
        return;
    }

    if (Amount <= 0.0f) return;

    float NewHP = FMath::Clamp(CurStat.CurHP - Amount, 0.0f, Stat.HP);
    if (CurStat.CurHP != NewHP)
    {
        CurStat.CurHP = NewHP;
        OnRep_CurStat();
    }
}

void AWPlayerState::IncreaseStamina(float Amount)
{
    AController* OwnerController = Cast<AController>(GetOwner());
    if (!OwnerController || !OwnerController->IsLocalController())
    {
        return;
    }

    if (Amount <= 0.0f) return;

    if (CurStat.CurStamina >= Stat.Stamina)
        return;

    float NewStamina = FMath::Clamp(CurStat.CurStamina + Amount, 0.0f, Stat.Stamina);
    if (CurStat.CurStamina != NewStamina)
    {
        CurStat.CurStamina = NewStamina;
        OnRep_CurStat();
    }

}

void AWPlayerState::DecreaseStamina(float Amount)
{
    AController* OwnerController = Cast<AController>(GetOwner());
    if (!OwnerController || !OwnerController->IsLocalController())
    {
        return;
    }

    if (Amount <= 0.0f) return;

    float NewStamina = FMath::Clamp(CurStat.CurStamina - Amount, 0.0f, Stat.Stamina);
    if (CurStat.CurStamina != NewStamina)
    {
        CurStat.CurStamina = NewStamina;
        OnRep_CurStat();
    }


}
/*-------------------------------------------------------------------------------
*                   네트워크
-------------------------------------------------------------------------------*/
void AWPlayerState::Server_AdjustCatchRange_Implementation(float Delta)
{
    CurStat.CurCatchRange = FMath::Clamp(CurStat.CurCatchRange + Delta * 50, 100.0f, Stat.CatchRange);
    UE_LOG(LogTemp, Warning, TEXT("[Server] Adjusted CatchRange: %f"), CurStat.CurCatchRange);
}

void AWPlayerState::OnRep_CurStat()
{
    if (MainWidgetRef)
    {
        if (MainWidgetRef->HPWidgetInstance)
        {
            MainWidgetRef->HPWidgetInstance->SetCurHP(CurStat.CurHP);
        }

        if (MainWidgetRef->StaminaWidgetInstance)
        {
            MainWidgetRef->StaminaWidgetInstance->SetCurStamina(CurStat.CurStamina);
        }
    }
}

void AWPlayerState::OnRep_Stat()
{
    if (MainWidgetRef)
    {
        if (MainWidgetRef->HPWidgetInstance)
        {
            MainWidgetRef->HPWidgetInstance->SetMaxHP(Stat.HP);
        }

        if (MainWidgetRef->StaminaWidgetInstance)
        {
            MainWidgetRef->StaminaWidgetInstance->SetMaxStamina(Stat.Stamina);
        }
    }
}

void AWPlayerState::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
    Super::GetLifetimeReplicatedProps(OutLifetimeProps);

    DOREPLIFETIME(AWPlayerState, Stat);
    DOREPLIFETIME(AWPlayerState, CurStat);
    DOREPLIFETIME(AWPlayerState, PlayerMoney);
}


void AWPlayerState::Server_DecreaseMoney_Implementation(float Amount)
{
    PlayerMoney -= Amount;
    OnRep_PlayerMoney();
}


void AWPlayerState::OnRep_PlayerMoney()
{
    if (MainWidgetRef)
    {
        MainWidgetRef->PlayerMoneyWidgetInstance->SetPlayerMoney(PlayerMoney);
    }
}