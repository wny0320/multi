// Fill out your copyright notice in the Description page of Project Settings.


#include "WGameState.h"
#include "WGameInstance.h"
#include "Net/UnrealNetwork.h"

AWGameState::AWGameState()
{
}

void AWGameState::InitializeLevelMoney()
{
    Money = FMath::RandRange(7000, 10000); 
    CurMoney = 0;
    UE_LOG(LogTemp, Warning, TEXT("MaxMoney ÃÊ±âÈ­µÊ: %f"), Money);
}

void AWGameState::AddExtractedMoney(int32 ItemPrice)
{
    CurMoney += ItemPrice;
    UE_LOG(LogTemp, Log, TEXT("¾ÆÀÌÅÛ ÃßÃâµÊ: +%d, ÇöÀç ÃÑ¾×: %f / %f"), ItemPrice, CurMoney, Money);

    UE_LOG(LogTemp, Warning, TEXT("[AWGameState] AddExtractedMoney: +%d"), ItemPrice);
    UE_LOG(LogTemp, Warning, TEXT("[AWGameState] Current CurMoney: %.0f / MaxMoney: %.0f"), CurMoney, Money);
}

void AWGameState::HandlePhaseEnd()
{
    int32 Surplus = FMath::Max(0, CurMoney - Money);

    if (Surplus > 0)
    {
        if (GetGameInstance())
        {
            UWGameInstance* GI = Cast<UWGameInstance>(GetGameInstance());
            if (GI)
            {
                GI->AddMoney(Surplus);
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
