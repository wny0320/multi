// Fill out your copyright notice in the Description page of Project Settings.
#define Grabbable ECC_GameTraceChannel1

#include "WHead.h"

// Sets default values
AWHead::AWHead()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	Head = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Head"));
	RootComponent = Head;
	Head->SetSimulatePhysics(true);
	Head->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
	Head->SetCollisionObjectType(Grabbable);
	Head->SetCollisionResponseToAllChannels(ECR_Ignore);
	Head->SetGenerateOverlapEvents(true);

	Head->SetIsReplicated(true);
	SetReplicates(true);
	SetReplicateMovement(true);

	GrabbedActor = CreateDefaultSubobject<UWGrabTargetComponent>(TEXT("GrabbedActor"));
}

// Called when the game starts or when spawned
void AWHead::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void AWHead::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

