#pragma once

#include "CoreMinimal.h"
#include "HAL/Runnable.h"
#include "Containers/Queue.h"

class FSocket;

// FRunnable을 상속받는 네트워크 워커 클래스
class FNetworkWorker : public FRunnable
{
public:
    // 생성자: 서버 IP, 포트, 그리고 스레드 간 통신을 위한 큐를 받습니다.
    FNetworkWorker(FString InIp, int32 InPort, TQueue<TArray<uint8>, EQueueMode::Spsc>* InReceivedPacketsQueue);
    virtual ~FNetworkWorker();

    // FRunnable 인터페이스 구현
    virtual bool Init() override;
    virtual uint32 Run() override;
    virtual void Stop() override;
    virtual void Exit() override;

    void EnqueueToSend(const TArray<uint8>& PacketData);

private:
    // 스레드를 제어하기 위한 플래그
    FThreadSafeBool bStopThread;

    // 서버 정보
    FString ServerIP;
    int32 ServerPort;

    // 소켓 객체
    FSocket* Socket;

    // 스레드 간 통신을 위한 큐 (워커 스레드 -> 게임 스레드)
    // Spsc: Single-Producer, Single-Consumer (한 스레드는 넣기만, 다른 스레드는 빼기만 함)
    TQueue<FString, EQueueMode::Spsc>* ReceivedMessages;
    TQueue<TArray<uint8>, EQueueMode::Spsc>* ReceivedPacketsQueue;
    TQueue<TArray<uint8>, EQueueMode::Spsc> SendQueue;
};
