// Fill out your copyright notice in the Description page of Project Settings.


#include "TitleWidgetBase.h"
#include "Components/Button.h"
#include "Components/EditableTextBox.h"
#include "../MyGameInstance.h"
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
}

void UTitleWidgetBase::HostGame()
{
	UMyGameInstance* GI = Cast<UMyGameInstance>(UGameplayStatics::GetGameInstance(GetWorld()));
	if (NicknameTextBox)
	{
		if (GI)
		{
			GI->UserNickname = NicknameTextBox->GetText().ToString();
		}
	}
}

void UTitleWidgetBase::JoinGame()
{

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