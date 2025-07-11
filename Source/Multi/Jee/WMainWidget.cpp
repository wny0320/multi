// Fill out your copyright notice in the Description page of Project Settings.


#include "WMainWidget.h"
#include "WPlayerState.h"
#include "Components/CanvasPanelSlot.h"

void UWMainWidget::NativeConstruct()
{
    Super::NativeConstruct();

    APlayerController* PC = GetOwningPlayer();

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