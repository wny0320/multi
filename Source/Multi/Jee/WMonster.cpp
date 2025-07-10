// Fill out your copyright notice in the Description page of Project Settings.


#include "WMonster.h"

// Sets default values
AWMonster::AWMonster()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

// Called when the game starts or when spawned
void AWMonster::BeginPlay()
{
	Super::BeginPlay();

	//collision에 overlap되었을때 시작
	/*if (MonsterCollision)
	{
		MonsterCollision->OnComponentBeginOverlap.AddDynamic(this, &AWMonster::OnOverlapBegin);
	}*/
	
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

