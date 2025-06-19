// Fill out your copyright notice in the Description page of Project Settings.


#include "MyGameInstance.h"
#include "Engine/Engine.h"
#include "Kismet/GameplayStatics.h"

void UMyGameInstance::SetUserNickname(FString Nickname)
{
	UserNickname = Nickname;
}

FString UMyGameInstance::GetUserNickname()
{
	return UserNickname;
}

void UMyGameInstance::OnNetworkFailureHandler(UWorld* World, UNetDriver* NetDriver, ENetworkFailure::Type FailureType, const FString& ErrorString)
{
	FString Options = FString::Printf(TEXT("?ErrorString=%s"), *ErrorString);

	LastErrorMessage = ErrorString;
	bIsNetworkError = true;
}

void UMyGameInstance::Init()
{
	Super::Init();

	if (GEngine)
	{
		GEngine->OnNetworkFailure().AddUObject(this, &UMyGameInstance::OnNetworkFailureHandler);
	}
}
