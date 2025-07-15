// Fill out your copyright notice in the Description page of Project Settings.
#define Grabbable ECC_GameTraceChannel1

#include "WSpawnZone.h"
#include "WHead.h"
#include "WCharacter.h"
#include "Engine/SkeletalMesh.h"
#include "UObject/ConstructorHelpers.h"
#include "WPlayerController.h"

// Sets default values
AWSpawnZone::AWSpawnZone()
{
    // Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
    PrimaryActorTick.bCanEverTick = true;

    Zone = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Zone"));
    RootComponent = Zone;


    ZoneCollision = CreateDefaultSubobject<UBoxComponent>(TEXT("ZoneCollision"));
    ZoneCollision->SetupAttachment(RootComponent);
    ZoneCollision->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
    ZoneCollision->SetCollisionObjectType(ECC_WorldDynamic);
    ZoneCollision->SetCollisionResponseToAllChannels(ECR_Ignore);
    ZoneCollision->SetCollisionResponseToChannel(Grabbable, ECR_Overlap);  // Head가 PhysicsBody여야 함
    ZoneCollision->SetGenerateOverlapEvents(true);


}

// Called when the game starts or when spawned
void AWSpawnZone::BeginPlay()
{
    Super::BeginPlay();

    ZoneCollision->OnComponentBeginOverlap.AddDynamic(this, &AWSpawnZone::OnZoneOverlap);
    UE_LOG(LogTemp, Warning, TEXT("Zone Collision AddDynamic"));

    DrawDebugBox(GetWorld(), ZoneCollision->GetComponentLocation(), ZoneCollision->GetScaledBoxExtent(), FColor::Red, false, 5.0f);
}

// Called every frame
void AWSpawnZone::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

}

void AWSpawnZone::OnZoneOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
    if (!HasAuthority()) return;

    AWHead* OverlappingHead = Cast<AWHead>(OtherActor);
    if (!OverlappingHead || !OverlappingHead->DeadPlayerController) return;

    // 죽은 플레이어 찾기
    APlayerController* DeadPC = Cast<APlayerController>(OverlappingHead->DeadPlayerController);
    if (!DeadPC) return;

    // 죽은 플레이어가 아직 Pawn을 가지고 있다면 리스폰 비활성화 상태일 수 있음
    if (AWCharacter* DeadChar = Cast<AWCharacter>(DeadPC->GetPawn()))
    {
        if (!DeadChar->IsPendingKillPending())
        {
            // 이미 존재하는 경우, 스폰 불필요
            return;
        }
    }
    // 리스폰 위치
    FVector RespawnLocation = GetActorLocation() + FVector(0, 0, 100);

    // 새 캐릭터 생성
    UWorld* World = GetWorld();
    if (!World)
    {
        return;
    }

    FActorSpawnParameters SpawnParams;
    SpawnParams.Owner = DeadPC;
    SpawnParams.Instigator = DeadPC->GetPawn();
    SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;

    AWCharacter* RespawnedChar = World->SpawnActor<AWCharacter>(
        AWCharacter::StaticClass(),
        RespawnLocation,
        FRotator::ZeroRotator,
        SpawnParams
    );
    if (RespawnedChar)
    {
        //RespawnedChar->bIsRespawned = true;
        USkeletalMesh* MeshAsset = LoadObject<USkeletalMesh>(nullptr, TEXT("/Game/Woong/Character/SKM_Characterbase.SKM_Characterbase"));
        if (MeshAsset && RespawnedChar->GetMesh())
        {
            RespawnedChar->GetMesh()->SetSkeletalMesh(MeshAsset);
        }

        // 그리고 모든 클라이언트에게 메시 설정 요청
        RespawnedChar->Multicast_ApplyRespawnMesh();
        DeadPC->Possess(RespawnedChar);

        // HP 1로 부활
        if (AWPlayerState* PS = RespawnedChar->GetPlayerState<AWPlayerState>())
        {
            PS->CurStat.CurHP = 1.0f;
        }
        if (AWPlayerController* PC = Cast<AWPlayerController>(DeadPC))
        {
            PC->SetDefaultInputMode();
            PC->SetViewTarget(RespawnedChar);
        }

        // Head 제거
        OverlappingHead->Destroy();
    }
}

