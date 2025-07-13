// Fill out your copyright notice in the Description page of Project Settings.
#define Grabbable ECC_GameTraceChannel1

#include "WItem.h"
#include "Net/UnrealNetwork.h"
#include "WGrabComponent.h"
#include "WInterface.h"

// Sets default values
AWItem::AWItem()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	bReplicates = true;
		
	Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
	RootComponent = Mesh;
	Mesh->SetIsReplicated(true);
	SetReplicates(true);
	SetReplicateMovement(true);

	Mesh->SetSimulatePhysics(true);
	Mesh->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
	Mesh->SetCollisionObjectType(Grabbable);
	
	Mesh->SetCollisionResponseToAllChannels(ECR_Ignore);
	//Mesh->SetCollisionResponseToChannel(ECC_Visibility, ECR_Block);
	Mesh->SetGenerateOverlapEvents(true);

	GrabTargetComp = CreateDefaultSubobject<UWGrabTargetComponent>(TEXT("GrabTargetComp"));

	CanBeSoldComponent = CreateDefaultSubobject<UWCanBeSoldComponent>(TEXT("CanBeSoldComponent"));

}

// Called when the game starts or when spawned
void AWItem::BeginPlay()
{
	Super::BeginPlay();

		
	if (DT_Item)
	{
		FST_ItemStat* FoundStat = DT_Item->FindRow<FST_ItemStat>(ItemName, TEXT("Base"));
		if (FoundStat)
		{
			Stat = *FoundStat;

			float RandomRate = FMath::FRandRange(0.9f, 1.1f);
			CurStat.CurPrice = Stat.Price * RandomRate;
			CurStat.CurWeight = Stat.Weight;
		}
	}

}

// Called every frame
void AWItem::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	//Mesh->SetSimulatePhysics(true);
}

void AWItem::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(AWItem, Stat);
	DOREPLIFETIME(AWItem, CurStat);
}

void AWItem::OnLeftMouseClick_Implementation(AActor* ClickedBy)
{
	if (!ClickedBy) return;

	APawn* ClickedPawn = Cast<APawn>(ClickedBy);

	UWGrabComponent* GrabComp = ClickedPawn->FindComponentByClass<UWGrabComponent>();
	if (GrabComp)
	{
		GrabComp->TryGrab();
	}
}

void AWItem::OffLeftMouseClick_Implementation(AActor* ClickedBy)
{
	if (UWGrabComponent* GrabComp = ClickedBy->FindComponentByClass<UWGrabComponent>())
	{
		GrabComp->PutGrab(); // ¶Ç´Â ReleaseGrab()
	}
}
bool AWItem::CanBeGrabbed_Implementation() const
{
	return true;
}

bool AWItem::CanBePushed_Implementation() const
{
	return false;
}