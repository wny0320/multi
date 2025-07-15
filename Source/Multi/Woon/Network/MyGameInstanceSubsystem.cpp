#include "MyGameInstanceSubsystem.h"
#include "FNetworkWorker.h" // FNetworkWorker의 헤더를 포함
#include "HAL/RunnableThread.h"

void UMyGameInstanceSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
    Super::Initialize(Collection);
    NetworkThread = nullptr;
    NetworkWorker = nullptr;
    UE_LOG(LogTemp, Log, TEXT("NetworkSubsystem Initialized."));
}

// 서브시스템이 소멸될 때 (예: 게임 종료 시) 호출됩니다.
void UMyGameInstanceSubsystem::Deinitialize()
{
    // 게임이 종료되기 전에 스레드와 소켓을 반드시 안전하게 정리합니다.
    StopConnection();
    UE_LOG(LogTemp, Log, TEXT("NetworkSubsystem Deinitialized."));
    Super::Deinitialize();
}

// 매 프레임 실행되는 틱 함수
void UMyGameInstanceSubsystem::Tick(float DeltaTime)
{
    // 워커 스레드가 큐에 넣어둔 패킷이 있는지 확인합니다.
    if (!ReceivedPacketsQueue.IsEmpty())
    {
        TArray<uint8> PacketData;
        if (ReceivedPacketsQueue.Dequeue(PacketData))
        {
            // 델리게이트를 통해 수신된 패킷 데이터를 브로드캐스트합니다.
            // 이 델리게이트에 바인딩된 모든 함수가 호출됩니다.
            OnPacketReceived.Broadcast(PacketData);
        }
    }
}

TStatId UMyGameInstanceSubsystem::GetStatId() const
{
    RETURN_QUICK_DECLARE_CYCLE_STAT(UNetworkSubsystem, STATGROUP_Tickables);
}

// 연결 시작
bool UMyGameInstanceSubsystem::StartConnection(const FString& ServerIP, int32 ServerPort)
{
    if (NetworkThread)
    {
        UE_LOG(LogTemp, Warning, TEXT("Network thread is already running."));
        return false;
    }

    // 워커 인스턴스를 생성하고, 통신할 큐의 주소를 넘겨줍니다.
    NetworkWorker = new FNetworkWorker(ServerIP, ServerPort, &ReceivedPacketsQueue);

    // 시스템 스레드를 생성하고 실행합니다.
    NetworkThread = FRunnableThread::Create(NetworkWorker, TEXT("DBNetworkThread"));

    if (NetworkThread)
    {
        UE_LOG(LogTemp, Log, TEXT("Network thread created and started."));
        return true;
    }
    else
    {
        UE_LOG(LogTemp, Error, TEXT("Failed to create network thread."));
        delete NetworkWorker;
        NetworkWorker = nullptr;
        return false;
    }
}

// 연결 종료
void UMyGameInstanceSubsystem::StopConnection()
{
    if (NetworkWorker)
    {
        // 워커 스레드의 Run() 루프를 중단시키도록 신호를 보냅니다.
        NetworkWorker->Stop();
    }

    if (NetworkThread)
    {
        // 스레드가 완전히 종료될 때까지 대기합니다(true).
        NetworkThread->Kill(true);
        delete NetworkThread;
        NetworkThread = nullptr;
    }

    if (NetworkWorker)
    {
        delete NetworkWorker;
        NetworkWorker = nullptr;
    }
    UE_LOG(LogTemp, Log, TEXT("Network connection stopped and resources cleaned up."));
}

// 데이터 전송
void UMyGameInstanceSubsystem::SendPacket(const TArray<uint8>& PacketData)
{
    if (NetworkWorker)
    {
        // 워커에 있는 함수를 호출하여 데이터를 전송 큐에 넣습니다 (FNetworkWorker 수정 필요).
        // NetworkWorker->EnqueueToSend(PacketData);
    }
}
