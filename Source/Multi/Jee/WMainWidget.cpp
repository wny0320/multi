// Fill out your copyright notice in the Description page of Project Settings.


#include "WMainWidget.h"
#include "WPlayerState.h"
#include "WGameState.h"
#include "WGameInstance.h"
#include "Components/CanvasPanelSlot.h"

void UWMainWidget::NativeConstruct()
{
    Super::NativeConstruct();

    APlayerController* PC = GetOwningPlayer();
    AWGameState* MyGameSate = GetWorld()->GetGameState<AWGameState>();
    UWGameInstance* GI = GetWorld()->GetGameInstance<UWGameInstance>();

    if (HPWidget && PC)
    {
        HPWidgetInstance = CreateWidget<UHPWidget>(PC, HPWidget);
        if (HPWidgetInstance)
        {
            // 예: CanvasPanel에 추가
            UPanelWidget* RootPanel = Cast<UPanelWidget>(GetRootWidget());
            if (RootPanel)
            {
                RootPanel->AddChild(HPWidgetInstance);
            }
        }
    }

    if (StaminaWidget && PC)
    {
        StaminaWidgetInstance = CreateWidget<UStaminaWidget>(PC, StaminaWidget);
        if (StaminaWidgetInstance)
        {
            UPanelWidget* RootPanel = Cast<UPanelWidget>(GetRootWidget());
            if (RootPanel)
            {
                RootPanel->AddChild(StaminaWidgetInstance);
            }
        }
    }

    if (LevelMoneyWidget && MyGameSate)
    {
        LevelMoneyWidgetInstance = CreateWidget<ULevelMoneyWidget>(PC, LevelMoneyWidget);
        if (LevelMoneyWidgetInstance)
        {
            UPanelWidget* RootPanel = Cast<UPanelWidget>(GetRootWidget());
            if (RootPanel)
            {
                RootPanel->AddChild(LevelMoneyWidgetInstance);
            }
        }
        if (MyGameSate)
        {
            LevelMoneyWidgetInstance->SetCurLevelMoney(MyGameSate->CurMoney);
            LevelMoneyWidgetInstance->SetMaxLevelMoney(MyGameSate->Money);
        }
    }
    if (PlayerMoneyWidget && GI)
    {
        PlayerMoneyWidgetInstance = CreateWidget<UPlayerMoneyWidget>(PC, PlayerMoneyWidget);
        if (PlayerMoneyWidgetInstance)
        {
            UPanelWidget* RootPanel = Cast<UPanelWidget>(GetRootWidget());
            if (RootPanel)
            {
                RootPanel->AddChild(PlayerMoneyWidgetInstance);
            }
        }
        if (GI)
        {
            PlayerMoneyWidgetInstance->SetPlayerMoney(GI->PlayerMoney);
        }
    }


    if (HPWidgetInstance)
    {
        UCanvasPanelSlot* HPSlot = Cast<UCanvasPanelSlot>(HPWidgetInstance->Slot);
        if (HPSlot)
        {
            HPSlot->SetPosition(FVector2D(0.f, 0.f));
        }
    }

    if (StaminaWidgetInstance)
    {
        UCanvasPanelSlot* StaminaSlot = Cast<UCanvasPanelSlot>(StaminaWidgetInstance->Slot);
        if (StaminaSlot)
        {
            StaminaSlot->SetPosition(FVector2D(0.f, 65.f));
        }
    }

    if (LevelMoneyWidgetInstance)
    {
        UCanvasPanelSlot* LevelMoneySlot = Cast<UCanvasPanelSlot>(LevelMoneyWidgetInstance->Slot);
        if (LevelMoneySlot)
        {
            LevelMoneySlot->SetAnchors(FAnchors(1.f, 0.f, 1.f, 0.f)); 
            LevelMoneySlot->SetAlignment(FVector2D(0.5f, 0.5f));
            LevelMoneySlot->SetPosition(FVector2D(-190.f, 40.f));
            LevelMoneySlot->SetAutoSize(true);
            /*LevelMoneySlot->SetAnchors(FAnchors(1.f, 0.f, 1.f, 0.f));
            LevelMoneySlot->SetAlignment(FVector2D(1.0f, 0.0f));      
            LevelMoneySlot->SetPosition(FVector2D(-20.f, 20.f));*/
        }
    }

    if (PlayerMoneyWidgetInstance)
    {
        UCanvasPanelSlot* PlayerMoneySlot = Cast<UCanvasPanelSlot>(PlayerMoneyWidgetInstance->Slot);
        if (PlayerMoneySlot)
        {
            PlayerMoneySlot->SetAnchors(FAnchors(0.5f, 0.f));
            PlayerMoneySlot->SetAlignment(FVector2D(0.5f, 0.f));
            PlayerMoneySlot->SetPosition(FVector2D(-150.f, 20.f));
        }
    }
 


    APlayerController* PlayerControl = GetOwningPlayer();
    if (!PlayerControl) return;

    AWPlayerState* PlayerStat = PlayerControl->GetPlayerState<AWPlayerState>();
    if (!PlayerStat) return;

    if (HPWidgetInstance)
    {
        HPWidgetInstance->SetCurHP(PlayerStat->CurStat.CurHP);
    }
    if (HPWidgetInstance)
    {
        HPWidgetInstance->SetMaxHP(PlayerStat->Stat.HP);
    }

    if (StaminaWidgetInstance)
    {
        StaminaWidgetInstance->SetCurStamina(PlayerStat->CurStat.CurStamina);
    }
    if (StaminaWidgetInstance)
    {
        StaminaWidgetInstance->SetMaxStamina(PlayerStat->Stat.Stamina);
    }
}