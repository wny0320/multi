// Fill out your copyright notice in the Description page of Project Settings.
#define Grabbable ECC_GameTraceChannel1

#include "WShopItemBase.h"
#include "WGrabComponent.h"
#include "WInterface.h"

// Sets default values
AWShopItemBase::AWShopItemBase()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	
	ShopItemMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("ShopItemMesh"));
	RootComponent = ShopItemMesh;
	ShopItemMesh->SetIsReplicated(true);
	SetReplicates(true);
	SetReplicateMovement(true);

	UseComp = CreateDefaultSubobject<UWUseItemComponent>(TEXT("UseComp"));
	GrabTargetComp = CreateDefaultSubobject<UWGrabTargetComponent>(TEXT("GrabTargetComp"));
	ShopComp = CreateDefaultSubobject<UWShopComponent>(TEXT("ShopComp"));

	ShopItemMesh->SetSimulatePhysics(true);
	ShopItemMesh->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
	ShopItemMesh->SetCollisionObjectType(Grabbable);

	ShopItemMesh->SetCollisionResponseToAllChannels(ECR_Ignore);
	ShopItemMesh->SetGenerateOverlapEvents(true);

	
}

// Called when the game starts or when spawned
void AWShopItemBase::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void AWShopItemBase::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void AWShopItemBase::ApplyEffect(AWCharacter* TargetCharacter)
{
	if (!UseComp || !UseComp->canUse)
	{
		UE_LOG(LogTemp, Warning, TEXT("Item %s cannot be used yet."), *GetName());
		return;
	}
}

void AWShopItemBase::OnLeftMouseClick_Implementation(AActor* ClickedBy)
{
	if (!ClickedBy) return;

	APawn* ClickedPawn = Cast<APawn>(ClickedBy);

	UWGrabComponent* GrabComp = ClickedPawn->FindComponentByClass<UWGrabComponent>();
	if (GrabComp)
	{
		GrabComp->TryGrab();
	}
}

void AWShopItemBase::OffLeftMouseClick_Implementation(AActor* ClickedBy)
{
	if (UWGrabComponent* GrabComp = ClickedBy->FindComponentByClass<UWGrabComponent>())
	{
		GrabComp->PutGrab(); // ¶Ç´Â ReleaseGrab()
	}
}

bool AWShopItemBase::CanBeGrabbed_Implementation() const
{
	return false;
}

bool AWShopItemBase::CanBePushed_Implementation() const
{
	return false;
}
