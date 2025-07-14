// Fill out your copyright notice in the Description page of Project Settings.


#include "DialogManagerGISubsystem.h"
#include "HttpModule.h"
#include "Interfaces/IHttpResponse.h"
#include "Interfaces/IHttpRequest.h"
#include "../Jee/WPlayerController.h"
#include "../Jee/WGameModeBase.h"


void UDialogManagerGISubsystem::StartConversation(const FName& SpeakerName, const FString& Dialog)
{


}

void UDialogManagerGISubsystem::AddToDialogHistory(const FName& SpeakerName, const FString& Dialog)
{
	FDialogData DialogData;
	DialogData.DialogID = DialogHistory.Num();
	DialogData.SpeakerName = SpeakerName;
	DialogData.Dialog = Dialog;

	DialogHistory.Add(DialogData);

}

void UDialogManagerGISubsystem::CallLLMAPI(const FString& Prompt, int32 PlayerId, AWPlayerController* Requestor)
{
	FString Response;

	TSharedRef<IHttpRequest> Request = FHttpModule::Get().CreateRequest();

	// 설정 파일에서 API Key 가져오기
	FString APIKey;
	if (GConfig)
	{
		GConfig->GetString(
			TEXT("Cred"),
			TEXT("CHATGPT_API_KEY"),
			APIKey,
			FPaths::ProjectConfigDir() / TEXT("Cred.ini")
		);
	}

	// ChatGPT API 호출 정보 작성
	Request->SetURL("https://api.openai.com/v1/chat/completions");
	Request->SetVerb("POST");
	Request->SetHeader("Content-Type", "application/json");
	Request->SetHeader("Authorization", "Bearer " + APIKey);

	TSharedPtr<FJsonObject> RequestData = MakeShareable(new FJsonObject);
	RequestData->SetStringField("model", "gpt-3.5-turbo");

	// Prompt 작성
	FString SystemPrompt = "";

	TArray<TSharedPtr<FJsonValue>> MessagesArray;

	TSharedPtr<FJsonObject> SystemMessage = MakeShareable(new FJsonObject);
	SystemMessage->SetStringField("role", "system");
	SystemMessage->SetStringField("content", TEXT(
		"This conversation simulates a conversation between multiple players."
		"Each player is identified as [Player 1], [Player 2] and can freely answer each other's questions. The Assistant must answer the questions accurately and honestly."
	));
	MessagesArray.Add(MakeShareable(new FJsonValueObject(SystemMessage)));

	// 이전 대화 이력
	for (const FDialogData& Dialog : DialogHistory)
	{
		TSharedPtr<FJsonObject> Msg = MakeShareable(new FJsonObject);
		Msg->SetStringField("role", Dialog.SpeakerName == "GPT" ? "assistant" : "user");
		Msg->SetStringField("content", Dialog.Dialog);
		MessagesArray.Add(MakeShareable(new FJsonValueObject(Msg)));
	}

	// 현재 사용자 입력
	TSharedPtr<FJsonObject> UserMessage = MakeShareable(new FJsonObject);
	UserMessage->SetStringField("role", "user");
	FString InputMessage = FString::Printf(TEXT("[Player %d] %s"), PlayerId, *Prompt);
	UserMessage->SetStringField("content", InputMessage);
	MessagesArray.Add(MakeShareable(new FJsonValueObject(UserMessage)));

	RequestData->SetArrayField("messages", MessagesArray);

	// 대화 내역에 추가
	FString SpeakerName = FString::Printf(TEXT("Player%d"), PlayerId);
	AddToDialogHistory(FName(*SpeakerName), InputMessage);

	// 요청 본문
	FString RequestBody;
	TSharedRef<TJsonWriter<>> Writer = TJsonWriterFactory<>::Create(&RequestBody);
	FJsonSerializer::Serialize(RequestData.ToSharedRef(), Writer);
	Request->SetContentAsString(RequestBody);

	// 응답 처리 바인딩
	Request->OnProcessRequestComplete().BindUObject(this, &UDialogManagerGISubsystem::OnResponseReceived, Requestor);
	Request->ProcessRequest();
	UE_LOG(LogTemp, Log, TEXT("Calling ChatGPT API"));
}

void UDialogManagerGISubsystem::OnResponseReceived(FHttpRequestPtr Request, FHttpResponsePtr Response, bool bWasSuccessful, AWPlayerController* Requestor)
{
	if (!bWasSuccessful || !Response.IsValid())
	{
		UE_LOG(LogTemp, Error, TEXT("Failed to call ChatGPT API"));
		return;
	}

	FString ResponseString = Response->GetContentAsString();
	UE_LOG(LogTemp, Log, TEXT("Response: %s"), *ResponseString);

	// JSON 응답 파싱
	TSharedPtr<FJsonObject> JsonResponse;
	TSharedRef<TJsonReader<>> Reader = TJsonReaderFactory<>::Create(ResponseString);

	if (!FJsonSerializer::Deserialize(Reader, JsonResponse) || !JsonResponse.IsValid())
	{
		UE_LOG(LogTemp, Error, TEXT("Failed to deserialize ChatGPT API response"));
		return;
	}

	// choices 필드에서 첫 번째 항목 파싱
	const TArray<TSharedPtr<FJsonValue>>* ChoicesArray;
	if (!JsonResponse->TryGetArrayField("choices", ChoicesArray) || ChoicesArray->Num() == 0)
	{
		UE_LOG(LogTemp, Error, TEXT("No choices available in the response"));
		return;
	}

	TSharedPtr<FJsonObject> ChoiceObject = (*ChoicesArray)[0]->AsObject();
	if (!ChoiceObject.IsValid())
	{
		UE_LOG(LogTemp, Error, TEXT("Invalid choice object"));
		return;
	}

	TSharedPtr<FJsonObject> MessageObject = ChoiceObject->GetObjectField(TEXT("message"));
	if (!MessageObject.IsValid())
	{
		UE_LOG(LogTemp, Error, TEXT("Invalid message object"));
		return;
	}

	FString Content = MessageObject->GetStringField(TEXT("content"));
	LastResponse = Content;

	AddToDialogHistory("GPT", Content);

	if (Requestor)
	{
		Requestor->S2C_Request(FText::FromString(FString::Printf(TEXT("GPT: %s"), *Content)));
	}

}

FString UDialogManagerGISubsystem::ParseMessageContent(TSharedPtr<FJsonObject> ChoiceObject)
{
	TSharedPtr<FJsonObject> MessageObject = ChoiceObject->GetObjectField(TEXT("message"));
	if (!MessageObject.IsValid())
	{
		UE_LOG(LogTemp, Error, TEXT("Invalid message object"));
		return TEXT("");
	}

	FString Content = MessageObject->GetStringField(TEXT("content"));
	LastResponse = Content;
	return LastResponse;

}

bool UDialogManagerGISubsystem::CheckIsCommand(FText const& ReceivedMessage)
{
	FString MessageString = ReceivedMessage.ToString();
	return MessageString.StartsWith(TEXT("cmd "));
}

void UDialogManagerGISubsystem::RecvMessage(FText const& Message, int32 PlayerId, AWPlayerController* Requestor)
{
	UE_LOG(LogTemp, Error, TEXT("Received: \"%s\""), *Message.ToString());
	if (CheckIsCommand(Message))
	{
		AWGameModeBase* GM = Cast<AWGameModeBase>(GetWorld()->GetAuthGameMode());
		if (GM)
		{
			GM->ExcuteCommand(Message);
		}
		else
		{
			UE_LOG(LogTemp, Error, TEXT("Invalid GameMode"));
		}
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("Is Not Command"));
	}

}


