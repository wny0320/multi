#include "FNetworkWorker.h"
#include "Sockets.h"
#include "SocketSubsystem.h"
#include "Interfaces/IPv4/IPv4Address.h"
#include "Common/UdpSocketBuilder.h"

FNetworkWorker::FNetworkWorker(FString InIp, int32 InPort, TQueue<TArray<uint8>, EQueueMode::Spsc>* InReceivedPacketsQueue)
    : bStopThread(false)
    , ServerIP(InIp)
    , ServerPort(InPort)
    , Socket(nullptr)
    , ReceivedPacketsQueue(InReceivedPacketsQueue) // 멤버 변수 이름 통일
{
}

FNetworkWorker::~FNetworkWorker()
{
    // 소켓과 큐 포인터 정리
    if (Socket)
    {
        ISocketSubsystem::Get(PLATFORM_SOCKETSUBSYSTEM)->DestroySocket(Socket);
        Socket = nullptr;
    }
    ReceivedMessages = nullptr;
}

bool FNetworkWorker::Init()
{
    UE_LOG(LogTemp, Log, TEXT("Network Worker: Initializing..."));
    return true;
}

uint32 FNetworkWorker::Run()
{
    // ----------------------------------------------------
    // 이 함수 안의 모든 코드는 별도의 스레드에서 실행됩니다.
    // ----------------------------------------------------

    // 1. 소켓 생성 및 서버 연결
    ISocketSubsystem* SocketSubsystem = ISocketSubsystem::Get(PLATFORM_SOCKETSUBSYSTEM);
    Socket = SocketSubsystem->CreateSocket(NAME_Stream, TEXT("NetworkWorkerSocket"), false);

    FIPv4Address IPAddress;
    FIPv4Address::Parse(ServerIP, IPAddress);
    FIPv4Endpoint Endpoint(IPAddress, ServerPort);

    if (!Socket->Connect(*Endpoint.ToInternetAddr()))
    {
        UE_LOG(LogTemp, Error, TEXT("Network Worker: Failed to connect to server. Thread terminating."));
        return 1; // 연결 실패 시 스레드 종료
    }
    UE_LOG(LogTemp, Log, TEXT("Network Worker: Connection established."));

    // 2. 스레드 메인 루프: Stop()이 호출될 때까지 계속 실행
    while (!bStopThread)
    {
        uint32 PendingDataSize = 0;
        if (Socket->HasPendingData(PendingDataSize) && PendingDataSize > 0)
        {
            TArray<uint8> ReceivedData;
            ReceivedData.SetNumUninitialized(PendingDataSize);
            int32 BytesRead = 0;

            if (Socket->Recv(ReceivedData.GetData(), ReceivedData.Num(), BytesRead))
            {
                // FString으로 변환하는 대신, 원시 데이터를 그대로 큐에 넣습니다.
                // ReceivedData의 크기는 BytesRead와 다를 수 있으므로 실제 읽은 만큼만 복사합니다.
                TArray<uint8> FinalPacketData;
                FinalPacketData.Append(ReceivedData.GetData(), BytesRead);

                if (ReceivedPacketsQueue)
                {
                    ReceivedPacketsQueue->Enqueue(FinalPacketData);
                }
            }
        }

        // CPU 사용량을 줄이기 위해 잠시 대기
        FPlatformProcess::Sleep(0.01f);
    }

    UE_LOG(LogTemp, Log, TEXT("Network Worker: Run loop finished."));
    return 0;
}

void FNetworkWorker::Stop()
{
    // 게임 스레드에서 이 함수를 호출하여 Run() 루프를 중단시킵니다.
    bStopThread = true;
}

void FNetworkWorker::Exit()
{
    UE_LOG(LogTemp, Log, TEXT("Network Worker: Exiting..."));
    // 소켓 닫기
    if (Socket)
    {
        Socket->Close();
    }
}
