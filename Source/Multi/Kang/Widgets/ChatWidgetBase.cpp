// Fill out your copyright notice in the Description page of Project Settings.


#include "ChatWidgetBase.h"
#include "Components/EditableTextBox.h"
#include "Components/Button.h"
#include "Components/ScrollBox.h"
#include "Components/TextBlock.h"
#include "Kismet/GameplayStatics.h"
//#include "DialogManagerGISubsystem.h"
#include "Engine/Font.h"
#include "../../Jee/WPlayerController.h"



void UChatWidgetBase::NativeConstruct()
{
	Super::NativeConstruct();
	
	ConsoleFont = LoadObject<UFont>(nullptr, TEXT("/Script/Engine.Font'/Game/Fonts/PxPlus_IBM_VGA8_Font.PxPlus_IBM_VGA8_Font'"));
	ConsoleFontInfo.FontObject = Cast<UObject>(ConsoleFont);
	ConsoleFontInfo.Size = 24;

	if (ChatInput)
	{
		ChatInput->OnTextChanged.AddDynamic(this, &UChatWidgetBase::OnChangedEvent);
		ChatInput->OnTextCommitted.AddDynamic(this, &UChatWidgetBase::OnCommittedEvent);
	}

	if (CursorText)
	{
		GetWorld()->GetTimerManager().SetTimer(CursorTimerHandle, this, &UChatWidgetBase::ToggleCursor, 0.5f, true);
		CursorText->SetText(FText::FromString("_"));
		CursorText->SetColorAndOpacity(FSlateColor(FLinearColor(0.f, 1.f, 0.f)));
	}

	if (UserInputText)
	{
		//UserInputText->SetAutoWrapText(true);
		UserInputText->SetText(FText::FromString(Prompt));
	}
}


void UChatWidgetBase::OnChangedEvent(const FText& Text)
{
	if (UserInputText)
	{
		PureUserInput = Text.ToString();
		FString Combined = Prompt + Text.ToString();
		UserInputText->SetText(FText::FromString(Combined));
	}
}

void UChatWidgetBase::OnCommittedEvent(const FText& Text, ETextCommit::Type CommitMethod)
{
	switch (CommitMethod)
	{
		case ETextCommit::OnEnter:
		{	
			AWPlayerController* PC = Cast<AWPlayerController>(GetOwningPlayer());
			if (PC)
			{
				if (PureUserInput == "cmd exit")
				{
					PC->CloseConsoleWidget();
				}
				else
				{
					PC->C2S_Request(FText::FromString(PureUserInput));
				}
			}
			AddMessage(UserInputText->GetText());
			UserInputText->SetText(FText::GetEmpty());
			ChatInput->SetText(FText::GetEmpty());
			PureUserInput = TEXT("");
		}

		case ETextCommit::OnCleared:
		{
			ChatInput->SetUserFocus(GetOwningPlayer());
		}
	}
}


void UChatWidgetBase::AddMessage(const FText& Text)
{
	UTextBlock* NewMessage = NewObject<UTextBlock>(ChatScroll);
	if (IsValid(NewMessage))
	{
		NewMessage->SetText(Text);
		NewMessage->SetColorAndOpacity(FLinearColor(0.f, 1.f, 0.f, 1.f));
		if (ConsoleFont)
		{
			NewMessage->SetFont(ConsoleFontInfo);
		}
		else
		{
			FSlateFontInfo NewFont = NewMessage->GetFont();
			NewFont.Size = 24;
			NewMessage->SetFont(NewFont);
		}

		ChatScroll->AddChild(NewMessage);
		ChatScroll->ScrollToEnd();
	}
}

void UChatWidgetBase::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);
}

//void UChatWidgetBase::OnDialogUpdated()
//{
//}

void UChatWidgetBase::StartTypingEffect(const FString& InText)
{
	FTypingLine NewLine;
	NewLine.FullText = InText;
	NewLine.CurrentIndex = 0;

	NewLine.TextBlock = NewObject<UTextBlock>(ChatScroll);
	if (NewLine.TextBlock)
	{
		NewLine.TextBlock->SetAutoWrapText(true);
		NewLine.TextBlock->SetColorAndOpacity(FLinearColor(0.f, 1.f, 0.f, 1.f));
		NewLine.TextBlock->SetFont(ConsoleFontInfo);
		NewLine.TextBlock->SetText(FText::FromString(""));
		ChatScroll->AddChild(NewLine.TextBlock);
		ChatScroll->ScrollToEnd();
	}

	TypingQueue.Add(NewLine);

	if (!GetWorld()->GetTimerManager().IsTimerActive(TypingTimerHandle))
	{
		GetWorld()->GetTimerManager().SetTimer(
			TypingTimerHandle,
			this,
			&UChatWidgetBase::UpdateTypingEffect,
			0.05f,
			true
		);
	}
}

void UChatWidgetBase::UpdateTypingEffect()
{
	if (TypingQueue.Num() == 0)
	{
		GetWorld()->GetTimerManager().ClearTimer(TypingTimerHandle);
		return;
	}

	FTypingLine& CurrentLine = TypingQueue[0];

	if (!CurrentLine.TextBlock || CurrentLine.CurrentIndex >= CurrentLine.FullText.Len())
	{
		UserInputText->SetText(FText::FromString(Prompt));
		TypingQueue.RemoveAt(0);
		return;
	}
	FString PartialText = CurrentLine.FullText.Left(++CurrentLine.CurrentIndex);
	CurrentLine.TextBlock->SetText(FText::FromString(PartialText));
	ChatScroll->ScrollToEnd();
	
}

void UChatWidgetBase::ToggleCursor()
{
	if (CursorText)
	{
		bool bVisible = CursorText->GetVisibility() == ESlateVisibility::Visible;
		CursorText->SetVisibility(bVisible ? ESlateVisibility::Hidden : ESlateVisibility::Visible);
	}
}
