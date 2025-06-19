// Fill out your copyright notice in the Description page of Project Settings.


#include "TitleWidgetBase.h"
#include "Components/Button.h"
#include "Components/EditableTextBox.h"
#include "../MyGameInstance.h"
#include "Components/Border.h"
#include "TitlePlayerController.h"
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
}

void UTitleWidgetBase::HostGame()
{
	if (SetNickNameBorder)
	{
		SetNickNameBorder->SetVisibility(ESlateVisibility::Visible);
		bIsHostFlag = true;
	}
}

void UTitleWidgetBase::JoinGame()
{
	if (SetNickNameBorder)
	{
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
		UMyGameInstance* GI = Cast<UMyGameInstance>(UGameplayStatics::GetGameInstance(GetWorld()));
		if (IsValid(NicknameTextBox))
		{
			if (NicknameTextBox->GetText().IsEmpty())
			{
				UE_LOG(LogTemp, Warning, TEXT("Nickname Text Is Empty"));
				return;
			}
			if (IsValid(GI))
			{
				if (bIsHostFlag == true)
				{
					UE_LOG(LogTemp, Warning, TEXT("Host"));
					GI->UserNickname = NicknameTextBox->GetText().ToString();
					UGameplayStatics::OpenLevel(GetWorld(), FName(TEXT("W_LobbyMap")), true, TEXT("listen"));
				}
				else
				{
					UE_LOG(LogTemp, Warning, TEXT("Connect"));
					GI->UserNickname = NicknameTextBox->GetText().ToString();
					FString OptionsString = FString::Printf(TEXT("?Nickname=%s"), *GI->UserNickname);
					UGameplayStatics::OpenLevel(GetWorld(), FName(TEXT("127.0.0.1")), true, OptionsString);
				}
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
