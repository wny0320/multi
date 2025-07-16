// Fill out your copyright notice in the Description page of Project Settings.


#include "WGameState.h"
#include "WGameInstance.h"
#include "WPlayerController.h"
#include "Net/UnrealNetwork.h"

AWGameState::AWGameState()
{
}

void AWGameState::OnRep_Money()
{
    UE_LOG(LogTemp, Warning, TEXT("[Client] OnRep_Money: %f"), Money);

    // Controller에서 위젯 접근해서 갱신
    for (FConstPlayerControllerIterator It = GetWorld()->GetPlayerControllerIterator(); It; ++It)
    {
        if (AWPlayerController* PC = Cast<AWPlayerController>(It->Get()))
        {
            if (UWMainWidget* MW = Cast<UWMainWidget>(PC->WidgetInstance))
            {
                if (MW->LevelMoneyWidgetInstance)
                {
                    MW->LevelMoneyWidgetInstance->SetMaxLevelMoney(Money);
                }
            }
        }
    }
}

void AWGameState::OnRep_CurMoney()
{
    UE_LOG(LogTemp, Warning, TEXT("[Client] OnRep_CurMoney: %f"), CurMoney);

    for (FConstPlayerControllerIterator It = GetWorld()->GetPlayerControllerIterator(); It; ++It)
    {
        if (AWPlayerController* PC = Cast<AWPlayerController>(It->Get()))
        {
            if (UWMainWidget* MW = Cast<UWMainWidget>(PC->WidgetInstance))
            {
                if (MW->LevelMoneyWidgetInstance)
                {
                    MW->LevelMoneyWidgetInstance->SetCurLevelMoney(CurMoney);
                }

            }
        }
    }
}

void AWGameState::InitializeLevelMoney()
{
    if (!HasAuthority()) return;

    float NewMoney = FMath::RandRange(7000, 10000);
    CurMoney = 0;
    
    if (Money != NewMoney)
    {
        Money = NewMoney;
        OnRep_Money();
    }
    
    OnRep_CurMoney();
    
    UE_LOG(LogTemp, Warning, TEXT("MaxMoney 초기화됨: %f"), Money);
   
}

void AWGameState::AddExtractedMoney(int32 ItemPrice)
{
    CurMoney += ItemPrice;
    UE_LOG(LogTemp, Log, TEXT("아이템 추출됨: +%d, 현재 총액: %f / %f"), ItemPrice, CurMoney, Money);

    UE_LOG(LogTemp, Warning, TEXT("[AWGameState] AddExtractedMoney: +%d"), ItemPrice);
    UE_LOG(LogTemp, Warning, TEXT("[AWGameState] Current CurMoney: %.0f / MaxMoney: %.0f"), CurMoney, Money);
 
    for (APlayerState* PS : PlayerArray)
    {
        if (AWPlayerState* WPS = Cast<AWPlayerState>(PS))
        {
            if (AWPlayerController* PC = Cast<AWPlayerController>(WPS->GetOwner()))
            {

                PC->UpdateLevelMoneyUI();

            }
        }
    }

    CheckGameEnd();
}

void AWGameState::HandlePhaseEnd()
{
    if (GetGameInstance())
    {
        if (IsWin == true)
        {
            UWGameInstance* GI = Cast<UWGameInstance>(GetGameInstance());
            if (GI)
            {
                GI->AddMoney(CurMoney);
            }
            CurMoney = 0;
        }
    }
}

void AWGameState::CheckGameEnd()
{
    if (CurMoney >= Money)
    {
        IsWin = true;
        EventGameClear();
        for (APlayerState* PS : PlayerArray)
        {
            if (APlayerController* PC = Cast<APlayerController>(PS->GetOwner()))
            {
                PC->ClientMessage(TEXT("Level Clear!"));
            }
        }
    }
}

void AWGameState::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
    Super::GetLifetimeReplicatedProps(OutLifetimeProps);
    DOREPLIFETIME(AWGameState, CurMoney);
    DOREPLIFETIME(AWGameState, Money);
}
