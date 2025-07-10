// Fill out your copyright notice in the Description page of Project Settings.


#include "WPlayerState.h"
#include "Net/UnrealNetwork.h"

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
    if (Amount <= 0.0f) return;

    if (CurStat.CurHP >= Stat.HP)
        return;

    CurStat.CurHP += Amount;

    if (CurStat.CurHP > Stat.HP)
    {
        CurStat.CurHP = Stat.HP;
    }
    UE_LOG(LogTemp, Warning, TEXT("Cur HP : %f"), CurStat.CurHP);
}

void AWPlayerState::DecreaseHP(float Amount)
{
    if (Amount <= 0.0f) return;

    CurStat.CurHP -= Amount;

    if (CurStat.CurHP < 0.0f)
    {
        CurStat.CurHP = 0.0f;
    }
    UE_LOG(LogTemp, Warning, TEXT("Cur HP : %f"), CurStat.CurHP);
}

void AWPlayerState::IncreaseStamina(float Amount)
{
    if (Amount <= 0.0f) return;

    if (CurStat.CurStamina >= Stat.Stamina)
        return;

    CurStat.CurStamina += Amount;

    if (CurStat.CurStamina > Stat.Stamina)
    {
        CurStat.CurStamina = Stat.Stamina;
    }
    UE_LOG(LogTemp, Warning, TEXT("Cur Stamina : %f"), CurStat.CurStamina);
}

void AWPlayerState::DecreaseStamina(float Amount)
{
    if (Amount <= 0.0f) return;

    CurStat.CurStamina -= Amount;

    if (CurStat.CurStamina < 0.0f)
    {
        CurStat.CurStamina = 0.0f;
    }
    UE_LOG(LogTemp, Warning, TEXT("Cur Stamina : %f"), CurStat.CurStamina);
}
/*-------------------------------------------------------------------------------
*                   네트워크
-------------------------------------------------------------------------------*/
void AWPlayerState::Server_AdjustCatchRange_Implementation(float Delta)
{
    CurStat.CurCatchRange = FMath::Clamp(CurStat.CurCatchRange + Delta * 50, 100.0f, Stat.CatchRange);
    UE_LOG(LogTemp, Warning, TEXT("[Server] Adjusted CatchRange: %f"), CurStat.CurCatchRange);
}

void AWPlayerState::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
    Super::GetLifetimeReplicatedProps(OutLifetimeProps);

    DOREPLIFETIME(AWPlayerState, Stat);
}
