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

    TArray<uint8> ReceiveBuffer; // 데이터를 누적할 버퍼
    const int32 HeaderSize = 4; // 4바이트 길이 헤더

    // 2. 스레드 메인 루프: Stop()이 호출될 때까지 계속 실행
    while (!bStopThread)
    {
        // [추가] 1. 보낼 데이터가 있는지 확인하고 전송
        TArray<uint8> PacketToSend;
        while (SendQueue.Dequeue(PacketToSend))
        {
            int32 BytesSent = 0;
            Socket->Send(PacketToSend.GetData(), PacketToSend.Num(), BytesSent);
        }

        uint32 PendingDataSize = 0;
        if (Socket->HasPendingData(PendingDataSize) && PendingDataSize > 0)
        {
            TArray<uint8> ReceivedData;
            ReceivedData.SetNumUninitialized(PendingDataSize);
            int32 BytesRead = 0;

            if (Socket->Recv(ReceivedData.GetData(), ReceivedData.Num(), BytesRead))
            {
                // 받은 데이터를 버퍼에 추가
                ReceiveBuffer.Append(ReceivedData.GetData(), BytesRead);
            }
        }

        // 버퍼에 완전한 패킷이 있는지 확인
        while (ReceiveBuffer.Num() >= HeaderSize)
        {
            // 1. 헤더에서 패킷 전체 길이를 읽습니다.
            int32 PacketLength = 0;
            FMemory::Memcpy(&PacketLength, ReceiveBuffer.GetData(), HeaderSize);

            // 2. 패킷이 완전히 도착했는지 확인합니다.
            if (ReceiveBuffer.Num() >= PacketLength)
            {
                // 3. 완전한 패킷 데이터를 추출합니다.
                TArray<uint8> FinalPacketData;
                FinalPacketData.Append(ReceiveBuffer.GetData() + HeaderSize, PacketLength - HeaderSize);

                // 4. 큐에 넣습니다.
                if (ReceivedPacketsQueue)
                {
                    ReceivedPacketsQueue->Enqueue(FinalPacketData);
                }

                // 5. 버퍼에서 처리한 패킷을 제거합니다.
                ReceiveBuffer.RemoveAt(0, PacketLength);
            }
            else
            {
                // 아직 패킷이 다 도착하지 않음. 다음 루프에서 마저 받습니다.
                break;
            }
        }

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

void FNetworkWorker::EnqueueToSend(const TArray<uint8>& PacketData)
{
    SendQueue.Enqueue(PacketData);
}
