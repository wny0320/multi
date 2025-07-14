// Fill out your copyright notice in the Description page of Project Settings.


#include "TitleWidgetBase.h"
#include "Components/Button.h"
#include "Components/EditableTextBox.h"
#include "../MyGameInstance.h"
#include "Components/Border.h"
#include "TitlePlayerController.h"
#include "Kismet/GameplayStatics.h"
#include "Http.h"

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

void UTitleWidgetBase::SinglePlayer()
{

}

void UTitleWidgetBase::Tutorial()
{

}

void UTitleWidgetBase::Settings()
{

}

void UTitleWidgetBase::QuitGame()
{

}

void UTitleWidgetBase::NicknameConfirm()
{
	if (IsValid(SetNickNameBorder))
	{
		if (IsValid(NicknameTextBox))
		{
			if (NicknameTextBox->GetText().IsEmpty())
			{
				UE_LOG(LogTemp, Warning, TEXT("Nickname Text Is Empty"));
				return;
			}
			if (bIsHostFlag == true)
			{
				UE_LOG(LogTemp, Warning, TEXT("Host"));
				NicknameTextBox->GetText().ToString(); // DB 닉네임 설정 기능 추가해야함
				FetchExternalIP();
			}
			else
			{
				UE_LOG(LogTemp, Warning, TEXT("Connect"));
				NicknameTextBox->GetText().ToString(); // DB 닉네임 설정 기능 추가해야함
				FString OptionsString = FString::Printf(TEXT("?Nickname=%s"), NULL);
				UGameplayStatics::OpenLevel(GetWorld(), FName(IpAddressTextBox->GetText().ToString()), true, OptionsString);
			}
		}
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

void UTitleWidgetBase::FetchExternalIP()
{
	// HTTP 요청 객체 생성
	TSharedRef<IHttpRequest, ESPMode::ThreadSafe> HttpRequest = FHttpModule::Get().CreateRequest();
	HttpRequest->SetURL("https://api.ipify.org"); // IP를 텍스트로 반환해주는 간단한 서비스
	HttpRequest->SetVerb("GET");

	// 요청 완료 시 호출될 람다 함수 바인딩
	HttpRequest->OnProcessRequestComplete().BindLambda([this](FHttpRequestPtr Request, FHttpResponsePtr Response, bool bWasSuccessful)
		{
			if (bWasSuccessful && Response.IsValid() && Response->GetResponseCode() == 200)
			{
				FString ExternalIP = Response->GetContentAsString();
				UE_LOG(LogTemp, Warning, TEXT("My External IP is: %s"), *ExternalIP);

				IpAddress = ExternalIP;

				UGameplayStatics::OpenLevel(GetWorld(), FName(TEXT("W_LobbyMap")), true, TEXT("listen"));
			}
			else
			{
				UE_LOG(LogTemp, Error, TEXT("Failed to fetch external IP."));
			}
		});

	// 요청 보내기
	HttpRequest->ProcessRequest();
}
