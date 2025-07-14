#include "DataReceiverActor.h"
#include "FNetworkWorker.h"
#include "HAL/RunnableThread.h"

ADataReceiverActor::ADataReceiverActor()
{
    PrimaryActorTick.bCanEverTick = true;
    NetworkThread = nullptr;
    NetworkWorker = nullptr;
}

void ADataReceiverActor::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    // --- 게임 스레드에서 안전하게 데이터 처리 ---
    // 큐에 메시지가 있는지 확인하고, 있다면 꺼내서 처리합니다.
    if (!ReceivedMessages.IsEmpty())
    {
        FString Message;
        if (ReceivedMessages.Dequeue(Message))
        {
            // 이 부분은 게임 스레드에서 실행되므로, UI 업데이트 등을 안전하게 할 수 있습니다.
            UE_LOG(LogTemp, Log, TEXT("GameThread received message: %s"), *Message);
        }
    }
}

void ADataReceiverActor::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
    Super::EndPlay(EndPlayReason);

    // 액터가 소멸되기 전에 스레드를 반드시 안전하게 종료하고 정리합니다.
    if (NetworkThread)
    {
        // 스레드에 정지 신호를 보내고, 완료될 때까지 기다립니다 (true).
        NetworkThread->Kill(true);
        delete NetworkThread;
        NetworkThread = nullptr;
    }

    if (NetworkWorker)
    {
        delete NetworkWorker;
        NetworkWorker = nullptr;
    }
}

// BeginPlay가 아니라, 명시적인 함수 호출 등으로 스레드를 시작하는 것이 좋습니다.
// 여기서는 BeginPlay를 예시로 사용합니다.
void ADataReceiverActor::BeginPlay()
{
    Super::BeginPlay();

    // 워커 클래스 인스턴스를 생성하고, 메시지 큐의 주소를 넘겨줍니다.
    NetworkWorker = new FNetworkWorker(ServerIP, ServerPort, &ReceivedMessages);

    // FRunnableThread::Create를 사용하여 실제 시스템 스레드를 생성하고 실행합니다.
    NetworkThread = FRunnableThread::Create(NetworkWorker, TEXT("MyNetworkWorkerThread"));

    if (NetworkThread)
    {
        UE_LOG(LogTemp, Log, TEXT("Network thread created and started."));
    }
    else
    {
        UE_LOG(LogTemp, Error, TEXT("Failed to create network thread."));
        delete NetworkWorker;
        NetworkWorker = nullptr;
    }
}
