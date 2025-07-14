// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "Http.h"
#include "DialogManagerGISubsystem.generated.h"

class AWPlayerController;

USTRUCT(BlueprintType)
struct FDialogData
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadWrite)
	int32 DialogID;

	UPROPERTY(BlueprintReadWrite)
	FName SpeakerName;

	UPROPERTY(BlueprintReadWrite)
	FString Dialog;

};

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnDialogHistoryUpdated);

/**
 * 
 */
UCLASS()
class MULTI_API UDialogManagerGISubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()
	
public:
	void StartConversation(const FName& SpeakerName, const FString& Dialog);

	void AddToDialogHistory(const FName& SpeakerName, const FString& Dialog);

	void CallLLMAPI(const FString& Prompt, int32 PlayerId, AWPlayerController* Requestor);

	void OnResponseReceived(FHttpRequestPtr Request, FHttpResponsePtr Response, bool bWasSuccessful, AWPlayerController* Requestor);

	FString ParseMessageContent(TSharedPtr<FJsonObject> ChoiceObject);

	//UPROPERTY(BlueprintAssignable, Category = "Dialog")
	//FOnDialogHistoryUpdated OnDialogHistoryUpdated;

	TArray<FDialogData> DialogHistory;

	FString LastResponse;

	UFUNCTION(BlueprintCallable)
	FString GetLastResponse() const { return LastResponse; }

	bool CheckIsCommand(FText const& ReceivedMessage);

	void RecvMessage(FText const& Message, int32 PlayerId, AWPlayerController* Requestor);
};