// Fill out your copyright notice in the Description page of Project Settings.
#define Grabbable ECC_GameTraceChannel1

#include "WHead.h"
#include "Net/UnrealNetwork.h"
#include "WGrabComponent.h"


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
	Head->SetCollisionResponseToChannel(ECC_WorldDynamic, ECR_Overlap);
	Head->SetGenerateOverlapEvents(true);

	Head->SetIsReplicated(true);
	SetReplicates(true);
	SetReplicateMovement(true);

	GrabbedTargetActor = CreateDefaultSubobject<UWGrabTargetComponent>(TEXT("GrabbedTargetActor"));
}

void AWHead::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(AWHead, DeadPlayerController);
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

void AWHead::OnLeftMouseClick_Implementation(AActor* ClickedBy)
{
	if (ACharacter* Char = Cast<ACharacter>(ClickedBy))
	{
		if (UWGrabComponent* GrabComp = Char->FindComponentByClass<UWGrabComponent>())
		{
			GrabComp->TryGrab();
			UE_LOG(LogTemp, Warning, TEXT("[AWHead] Grabbed by %s"), *Char->GetName());
		}
	}
}

void AWHead::OffLeftMouseClick_Implementation(AActor* ClickedBy)
{
	if (ACharacter* Char = Cast<ACharacter>(ClickedBy))
	{
		if (UWGrabComponent* GrabComp = Char->FindComponentByClass<UWGrabComponent>())
		{
			GrabComp->PutGrab();
			UE_LOG(LogTemp, Warning, TEXT("[AWHead] Released by %s"), *Char->GetName());
		}
	}
}

