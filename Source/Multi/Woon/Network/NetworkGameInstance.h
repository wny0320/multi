#pragma once

#include "CoreMinimal.h"
#include "Engine/GameInstance.h"
#include "NetworkGameInstance.generated.h"

// FlatBuffer 타입을 직접 포함하지 않고 전방 선언하여 컴파일 시간을 단축합니다.
namespace PacketData {
    struct S2C_CreateSessionResponse;
    struct S2C_CheckNicknameResponse;
    struct S2C_UpdateSessionBroadcast;
}

// 서버 응답에 따라 UI가 행동할 수 있도록 델리게이트를 정의합니다.
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnCreateSessionSuccess);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnCreateSessionFailure, const FString&, ErrorMessage);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnJoinSessionResult, bool, bIsNicknameAvailable, FString, HostIP);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnSessionUpdatedDelegate, const TArray<FString>&, PlayerNicknames, const FString&, HostIP);

UCLASS()
class MULTI_API UNetworkGameInstance : public UGameInstance
{
    GENERATED_BODY()

public:
    // 게임 인스턴스 생명주기 함수
    virtual void Init() override;
    virtual void Shutdown() override;

    // TitleWidget에서 호출할 함수들
    UFUNCTION(Category = "Network")
    void RequestCreateSession(const FString& Nickname);

    UFUNCTION(Category = "Network")
    void RequestCheckAndJoinSession(uint32 SessionID, const FString& Nickname, const FString& HostIP);

    // UI가 바인딩하여 응답을 받을 델리게이트들
    UPROPERTY(BlueprintAssignable, Category = "Network")
    FOnCreateSessionSuccess OnCreateSessionSuccess;

    UPROPERTY(BlueprintAssignable, Category = "Network")
    FOnCreateSessionFailure OnCreateSessionFailure;

    UPROPERTY(BlueprintAssignable, Category = "Network")
    FOnJoinSessionResult OnJoinSessionResult;

    UPROPERTY(BlueprintAssignable)
    FOnSessionUpdatedDelegate OnSessionUpdated;

private:
    // 네트워크 서브시스템에서 패킷을 받아 적절한 핸들러로 라우팅하는 함수
    UFUNCTION()
    void RoutePacket(const TArray<uint8>& PacketData);

    // 패킷 종류별 실제 처리 함수들
    void HandleCreateSessionResponse(const PacketData::S2C_CreateSessionResponse* Response);
    void HandleNicknameCheckResponse(const PacketData::S2C_CheckNicknameResponse* Response);
    void HandleSessionUpdate(const PacketData::S2C_UpdateSessionBroadcast* Response);

    // 임시 저장용 데이터 (참여 요청 시 사용)
    FString TempHostIPForJoin;

    // 네트워크 서브시스템 포인터
    UPROPERTY()
    TObjectPtr<class UMyGameInstanceSubsystem> NetworkSubsystem;
};
