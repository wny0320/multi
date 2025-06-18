// Fill out your copyright notice in the Description page of Project Settings.


#include "MyGameInstance.h"

void UMyGameInstance::SetUserNickname(FString Nickname)
{
	UserNickname = Nickname;
}

FString UMyGameInstance::GetUserNickname()
{
	return UserNickname;
}
