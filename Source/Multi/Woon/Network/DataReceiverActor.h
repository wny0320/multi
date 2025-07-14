#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Containers/Queue.h" // TQueue 사용을 위해 추가
#include "DataReceiverActor.generated.h"

// FRunnable, FRunnableThread 전방 선언
class FRunnable;
class FRunnableThread;

UCLASS()
class MULTI_API ADataReceiverActor : public AActor
{
    GENERATED_BODY()

public:
    ADataReceiverActor();
    virtual void BeginPlay() override;
    virtual void Tick(float DeltaTime) override;
    virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

public:
    // 서버 정보
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Networking")
    FString ServerIP = TEXT("15.164.111.122");

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Networking")
    int32 ServerPort = 32124;

private:
    // 워커 스레드를 관리할 객체
    FRunnableThread* NetworkThread;

    // 워커 스레드 인스턴스
    FRunnable* NetworkWorker;

    // 스레드 간 통신을 위한 큐
    TQueue<FString, EQueueMode::Spsc> ReceivedMessages;
};
