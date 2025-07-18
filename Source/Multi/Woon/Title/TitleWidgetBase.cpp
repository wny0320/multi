#include "TitleWidgetBase.h"
#include "../Network/NetworkGameInstance.h"
#include "Components/Button.h"
#include "Components/EditableTextBox.h"
#include "Components/Border.h"
#include "Kismet/GameplayStatics.h"

void UTitleWidgetBase::NativeConstruct()
{
    Super::NativeConstruct();

    if (HostButton)
    {
        HostButton->OnClicked.AddDynamic(this, &UTitleWidgetBase::HostGame);
    }
    if (JoinButton)
    {
        JoinButton->OnClicked.AddDynamic(this, &UTitleWidgetBase::JoinGame);
    }
    if (SingleButton)
    {
        SingleButton->OnClicked.AddDynamic(this, &UTitleWidgetBase::SinglePlayer);
    }
    if (TutorialButton)
    {
        TutorialButton->OnClicked.AddDynamic(this, &UTitleWidgetBase::Tutorial);
    }
    if (SettingButton)
    {
        SettingButton->OnClicked.AddDynamic(this, &UTitleWidgetBase::Settings);
    }
    if (QuitButton)
    {
        QuitButton->OnClicked.AddDynamic(this, &UTitleWidgetBase::QuitGame);
    }
    if (SetNickNameBorder)
    {
        SetNickNameBorder->SetVisibility(ESlateVisibility::Collapsed);
    }
    if (NicknameConfirmButton)
    {
        NicknameConfirmButton->OnClicked.AddDynamic(this, &UTitleWidgetBase::NicknameConfirm);
    }
    if (NicknameCancelButton)
    {
        NicknameCancelButton->OnClicked.AddDynamic(this, &UTitleWidgetBase::NicknameCancel);
    }

    UNetworkGameInstance* GI = GetGameInstance<UNetworkGameInstance>();
    if (GI)
    {
        GI->OnCreateSessionSuccess.AddDynamic(this, &UTitleWidgetBase::OnCreateSessionSuccess);
        GI->OnCreateSessionFailure.AddDynamic(this, &UTitleWidgetBase::OnCreateSessionFailure);
    }
}

void UTitleWidgetBase::HostGame()
{
    if (SetNickNameBorder)
    {
        IpAddressTextBox->SetVisibility(ESlateVisibility::Collapsed);
        IpAddressTextBox->SetText(FText::GetEmpty());
        SetNickNameBorder->SetVisibility(ESlateVisibility::Visible);
        bIsHostFlag = true;
    }
}

void UTitleWidgetBase::JoinGame()
{
    if (SetNickNameBorder)
    {
        IpAddressTextBox->SetVisibility(ESlateVisibility::Visible);
        SetNickNameBorder->SetVisibility(ESlateVisibility::Visible);
        bIsHostFlag = false;
    }
}

void UTitleWidgetBase::SinglePlayer() {}
void UTitleWidgetBase::Tutorial() {}
void UTitleWidgetBase::Settings() {}
void UTitleWidgetBase::QuitGame() {}

void UTitleWidgetBase::NicknameConfirm()
{
    if (!NicknameTextBox || NicknameTextBox->GetText().IsEmpty())
    {
        UE_LOG(LogTemp, Warning, TEXT("Nickname Text Is Empty"));
        return;
    }

    FString Nickname = NicknameTextBox->GetText().ToString();
    UNetworkGameInstance* GI = GetGameInstance<UNetworkGameInstance>();
    if (!GI)
    {
        UE_LOG(LogTemp, Error, TEXT("NetworkGameInstance를 찾을 수 없습니다!"));
        return;
    }

    if (bIsHostFlag)
    {
        UE_LOG(LogTemp, Log, TEXT("UI: GameInstance에 세션 생성을 요청합니다."));
        GI->RequestCreateSession(Nickname);
    }
    else
    {
        // TODO: 참여 로직 구현
    }
}

void UTitleWidgetBase::NicknameCancel()
{
    if (SetNickNameBorder)
    {
        if (NicknameTextBox)
        {
            NicknameTextBox->SetText(FText());
        }
        SetNickNameBorder->SetVisibility(ESlateVisibility::Collapsed);
    }
}

void UTitleWidgetBase::OnCreateSessionSuccess()
{
    UE_LOG(LogTemp, Log, TEXT("UI: 세션 생성 성공! 로비 맵(리슨서버)으로 이동합니다."));
    SetNickNameBorder->SetVisibility(ESlateVisibility::Collapsed);
    UGameplayStatics::OpenLevel(GetWorld(), FName(TEXT("W_LobbyMap")), true, TEXT("listen"));
}

void UTitleWidgetBase::OnCreateSessionFailure(const FString& ErrorMessage)
{
    UE_LOG(LogTemp, Error, TEXT("UI: 세션 생성 실패 - %s"), *ErrorMessage);
}