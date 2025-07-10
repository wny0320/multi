// Fill out your copyright notice in the Description page of Project Settings.


#include "WMonster.h"

// Sets default values
AWMonster::AWMonster()
{
 	// Set this pawn to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	MonsterCollision = CreateDefaultSubobject<UCapsuleComponent>(TEXT("MonsterCollision"));
	RootComponent = MonsterCollision;
	MonsterCollision->SetCapsuleHalfHeight(88.0f);
	MonsterCollision->SetCapsuleRadius(32.0f);
	MonsterCollision->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	MonsterCollision->SetCollisionObjectType(ECollisionChannel::ECC_WorldDynamic);
	MonsterCollision->SetCollisionResponseToAllChannels(ECollisionResponse::ECR_Ignore);
	MonsterCollision->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);

	MonsterMesh = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("MonsterMesh"));
	MonsterMesh->SetupAttachment(RootComponent);
}

// Called when the game starts or when spawned
void AWMonster::BeginPlay()
{
	Super::BeginPlay();
	
	if (MonsterCollision)
	{
		MonsterCollision->OnComponentBeginOverlap.AddDynamic(this, &AWMonster::OnOverlapBegin);
	}
}

// Called every frame
void AWMonster::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

// Called to bind functionality to input
void AWMonster::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

}

void AWMonster::OnOverlapBegin(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (AWCharacter* Player = Cast<AWCharacter>(OtherActor))
	{
		Player->OnHitByMonster(2.5f);
	}
}

