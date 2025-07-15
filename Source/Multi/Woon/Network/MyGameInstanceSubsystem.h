#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "Tickable.h"
#include "Containers/Queue.h"
#include "MyGameInstanceSubsystem.generated.h"

// FRunnable 및 FRunnableThread를 사용하기 위해 전방 선언
class FNetworkWorker;
class FRunnableThread;

// 수신된 패킷(원시 바이트 배열)을 브로드캐스트할 델리게이트 선언
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnPacketReceivedDelegate, const TArray<uint8>&, PacketData);

UCLASS()
class MULTI_API UMyGameInstanceSubsystem : public UGameInstanceSubsystem, public FTickableGameObject
{
	GENERATED_BODY()
public:
    // GameInstanceSubsystem의 생명주기 함수
    virtual void Initialize(FSubsystemCollectionBase& Collection) override;
    virtual void Deinitialize() override;

    // FTickableGameObject 인터페이스 (서브시스템이 틱을 하도록 설정)
    virtual void Tick(float DeltaTime) override;
    virtual TStatId GetStatId() const override;
    virtual bool IsTickable() const override { return !IsTemplate(); }

    // 외부에서 네트워크 연결을 제어하는 함수들
    UFUNCTION(BlueprintCallable, Category = "Network")
    bool StartConnection(const FString& ServerIP, int32 ServerPort);

    UFUNCTION(BlueprintCallable, Category = "Network")
    void StopConnection();

    // 외부에서 서버로 데이터를 전송하는 함수
    void SendPacket(const TArray<uint8>& PacketData);

    // 다른 객체들이 패킷 수신 이벤트를 구독할 수 있는 델리게이트
    UPROPERTY(BlueprintAssignable, Category = "Network")
    FOnPacketReceivedDelegate OnPacketReceived;

    // 스레드와 워커 객체 관리
    FRunnableThread* NetworkThread;
    FNetworkWorker* NetworkWorker;

    // 워커 스레드로부터 원시 패킷 데이터를 전달받는 스레드 안전 큐
    // FString 대신 TArray<uint8>를 사용하여 FlatBuffer 데이터를 직접 처리합니다.
    TQueue<TArray<uint8>, EQueueMode::Spsc> ReceivedPacketsQueue;
};
