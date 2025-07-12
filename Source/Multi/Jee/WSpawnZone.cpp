// Fill out your copyright notice in the Description page of Project Settings.
#define Grabbable ECC_GameTraceChannel1

#include "WSpawnZone.h"
#include "WHead.h"
#include "WCharacter.h"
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
    UE_LOG(LogTemp, Warning, TEXT("Overlap On!"));

    if (!HasAuthority()) return;

    AWHead* OverlappingHead = Cast<AWHead>(OtherActor);
    if (!OverlappingHead || !OverlappingHead->DeadPlayerController) return;
    UE_LOG(LogTemp, Warning, TEXT("Head is Overlapping!"));

    // 죽은 플레이어 찾기
    APlayerController* DeadPC = Cast<APlayerController>(OverlappingHead->DeadPlayerController);
    if (!DeadPC) return;
    UE_LOG(LogTemp, Warning, TEXT("DeadPlayer Find it!"));

    // 죽은 플레이어가 아직 Pawn을 가지고 있다면 리스폰 비활성화 상태일 수 있음
    if (AWCharacter* DeadChar = Cast<AWCharacter>(DeadPC->GetPawn()))
    {
        UE_LOG(LogTemp, Warning, TEXT("Character has a Pawn"));
        if (!DeadChar->IsPendingKillPending())
        {
            // 이미 존재하는 경우, 스폰 불필요
            return;
        }
        if (DeadChar)
        {
            UE_LOG(LogTemp, Warning, TEXT("DeadChar is valid"));
            UE_LOG(LogTemp, Warning, TEXT("IsPendingKillPending: %s"), DeadChar->IsPendingKillPending() ? TEXT("true") : TEXT("false"));
            UE_LOG(LogTemp, Warning, TEXT("IsDying: %s"), DeadChar->IsDying ? TEXT("true") : TEXT("false"));
            UE_LOG(LogTemp, Warning, TEXT("bIsDead: %s"), DeadChar->bIsDead ? TEXT("true") : TEXT("false"));
        }
    }
    UE_LOG(LogTemp, Warning, TEXT("Trying to Respawn Player"));
    // 리스폰 위치
    FVector RespawnLocation = GetActorLocation() + FVector(0, 0, 100);

    // 새 캐릭터 생성
    UWorld* World = GetWorld();
    if (!World)
    {
        UE_LOG(LogTemp, Error, TEXT("World is null!"));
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
    if (!RespawnedChar)
    {
        UE_LOG(LogTemp, Error, TEXT("Failed to spawn RespawnedChar!"));
        return;
    }

    UE_LOG(LogTemp, Warning, TEXT("RespawnedChar spawned successfully!"));
}

