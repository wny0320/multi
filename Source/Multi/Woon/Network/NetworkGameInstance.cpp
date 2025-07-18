#include "NetworkGameInstance.h"
#include "MyGameInstanceSubsystem.h"
#include "PacketData_generated.h" // FlatBuffer 헤더

void UNetworkGameInstance::Init()
{
    Super::Init();

    // 네트워크 서브시스템을 가져옵니다.
    NetworkSubsystem = GetSubsystem<UMyGameInstanceSubsystem>();
    if (NetworkSubsystem)
    {
        // 서브시스템의 패킷 수신 델리게이트에 우리의 라우팅 함수를 바인딩합니다.
        NetworkSubsystem->OnPacketReceived.AddDynamic(this, &UNetworkGameInstance::RoutePacket);

        // 서버에 연결 시도 (IP와 포트는 실제 서버 값으로 변경해야 합니다)
        // 로컬 테스트 시: "127.0.0.1", EC2 사용 시: EC2의 퍼블릭 IP
        if (NetworkSubsystem->StartConnection(TEXT("15.164.111.122"), 32124))
        {
            UE_LOG(LogTemp, Log, TEXT("NetworkGameInstance: 서버 연결 시도 중..."));
        }
        else
        {
            UE_LOG(LogTemp, Error, TEXT("NetworkGameInstance: 서버 연결 스레드 생성 실패."));
        }
    }
}

void UNetworkGameInstance::Shutdown()
{
    if (NetworkSubsystem)
    {
        // 게임 종료 시 연결을 안전하게 끊습니다.
        NetworkSubsystem->StopConnection();
    }
    Super::Shutdown();
}

// [핵심] 호스트(방 만들기) 요청 처리
void UNetworkGameInstance::RequestCreateSession(const FString& Nickname)
{
    if (!NetworkSubsystem) return;

    UE_LOG(LogTemp, Log, TEXT("GameInstance: 서버에 세션 생성을 요청합니다. Nickname = %s"), *Nickname);

    flatbuffers::FlatBufferBuilder Builder;
    auto NicknameOffset = Builder.CreateString(TCHAR_TO_UTF8(*Nickname));
    // ip_address는 서버가 직접 처리하므로 빈 문자열로 보냅니다.
    auto IpAddressOffset = Builder.CreateString("");

    auto CreateSessionReq = PacketData::CreateC2S_CreateSession(Builder, NicknameOffset, IpAddressOffset);
    auto PacketPayload = CreateSessionReq.Union();
    auto Packet = PacketData::CreatePacket(Builder, 0, PacketData::PacketPayload_C2S_CreateSession, PacketPayload);
    Builder.Finish(Packet);

    // --- 패킷 전송 (길이 헤더 포함) ---
    // 서버는 [4바이트 길이] + [데이터]를 기대하므로, 길이를 먼저 추가합니다.
    int32 PacketSizeWithHeader = Builder.GetSize() + 4;
    TArray<uint8> PacketDataToSend;
    PacketDataToSend.AddUninitialized(4); // 길이 정보를 위한 4바이트 공간 확보
    FMemory::Memcpy(PacketDataToSend.GetData(), &PacketSizeWithHeader, 4); // 길이 정보 복사
    PacketDataToSend.Append(Builder.GetBufferPointer(), Builder.GetSize()); // 실제 데이터 추가

    NetworkSubsystem->SendPacket(PacketDataToSend);
}

// 참여(닉네임 확인) 요청 처리
void UNetworkGameInstance::RequestCheckAndJoinSession(uint32 SessionID, const FString& Nickname, const FString& HostIP)
{
    // TODO: 참여 기능 구현 시 C2S_CheckNicknameRequest 패킷을 만들어 전송합니다.
}

// 모든 S2C 패킷을 수신하여 분기 처리하는 메인 라우터
void UNetworkGameInstance::RoutePacket(const TArray<uint8>& PacketData)
{
    // 수신된 데이터가 유효한지 확인
    if (PacketData.Num() == 0) return;

    auto Packet = PacketData::GetPacket(PacketData.GetData());
    if (!Packet)
    {
        UE_LOG(LogTemp, Error, TEXT("GameInstance: 수신된 데이터가 유효한 FlatBuffer 패킷이 아닙니다."));
        return;
    }

    // 패킷 타입에 따라 적절한 핸들러 호출
    switch (Packet->packet_pay_load_type())
    {
    case PacketData::PacketPayload_S2C_CreateSessionResponse:
        HandleCreateSessionResponse(Packet->packet_pay_load_as_S2C_CreateSessionResponse());
        break;

    case PacketData::PacketPayload_S2C_UpdateSessionBroadcast:
        HandleSessionUpdate(Packet->packet_pay_load_as_S2C_UpdateSessionBroadcast());
        break;  break;

    default:
        UE_LOG(LogTemp, Warning, TEXT("GameInstance: 처리할 수 없는 패킷을 수신했습니다. Type: %d"), static_cast<int>(Packet->packet_pay_load_type()));
        break;
    }
}

// 세션 생성 응답 처리
void UNetworkGameInstance::HandleCreateSessionResponse(const PacketData::S2C_CreateSessionResponse* Response)
{
    if (Response && Response->session_info())
    {
        uint32 SessionID = Response->session_info()->session_id();
        UE_LOG(LogTemp, Log, TEXT("GameInstance: 세션 생성 성공 응답 수신! Session ID: %u"), SessionID);
        // 성공 델리게이트를 호출하여 UI에 알립니다.
        OnCreateSessionSuccess.Broadcast();
    }
    else
    {
        UE_LOG(LogTemp, Error, TEXT("GameInstance: 세션 생성 실패 응답 수신."));
        // 실패 델리게이트를 호출하여 UI에 알립니다.
        OnCreateSessionFailure.Broadcast(TEXT("서버에서 세션을 생성하지 못했습니다."));
    }
}

// 닉네임 중복 확인 응답 처리
void UNetworkGameInstance::HandleNicknameCheckResponse(const PacketData::S2C_CheckNicknameResponse* Response)
{
    // TODO: 참여 기능 구현 시 완성합니다.
}

void UNetworkGameInstance::HandleSessionUpdate(const PacketData::S2C_UpdateSessionBroadcast* Response)
{
    if (!Response || !Response->session_info()) return;

    auto SessionInfo = Response->session_info();

    // 1. 플레이어 닉네임 목록을 TArray<FString>으로 변환
    TArray<FString> PlayerNicknames;
    if (SessionInfo->player_info())
    {
        for (const auto* Player : *SessionInfo->player_info())
        {
            if (Player && Player->nickname())
            {
                PlayerNicknames.Add(UTF8_TO_TCHAR(Player->nickname()->c_str()));
            }
        }
    }

    // 2. 호스트 IP 주소를 FString으로 변환
    FString HostIP = FString();
    if (SessionInfo->ip_address())
    {
        HostIP = UTF8_TO_TCHAR(SessionInfo->ip_address()->c_str());
    }

    // 3. 델리게이트를 호출하여 UI에 최신 정보를 전달
    OnSessionUpdated.Broadcast(PlayerNicknames, HostIP);
}