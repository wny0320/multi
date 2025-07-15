// Fill out your copyright notice in the Description page of Project Settings.
#define Grabbable ECC_EngineTraceChannel1

#include "WCart.h"
#include "Net/UnrealNetwork.h"
#include "WGrabTargetComponent.h"
#include "WGrabComponent.h"

// Sets default values
AWCart::AWCart()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	Cart = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Cart"));
	RootComponent = Cart;
	Cart->SetIsReplicated(true);
	SetReplicates(true);
	SetReplicateMovement(true);

	Cart->SetSimulatePhysics(true);
	Cart->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
	Cart->SetCollisionObjectType(Grabbable);
	Cart->SetCollisionResponseToAllChannels(ECR_Ignore);
	Cart->SetCollisionResponseToChannel(ECC_Visibility, ECR_Block);

	CartCollision = CreateDefaultSubobject<UBoxComponent>(TEXT("CartCollision"));
	CartCollision->SetupAttachment(Cart);
	CartCollision->SetBoxExtent(FVector(135.0f, 110.0f, 15.0f));


	/*Cart->SetMassOverrideInKg(NAME_None, 50.f);
	Cart->SetLinearDamping(1.0f);
	Cart->SetAngularDamping(2.0f);*/


	GrabComp = CreateDefaultSubobject<UWGrabComponent>(TEXT("GrabComponent"));
	GrabTargetComp = CreateDefaultSubobject<UWGrabTargetComponent>(TEXT("GrabTargetComponent"));
	PushableComp = CreateDefaultSubobject<UWPushableComponent>(TEXT("PushableComponent"));
}

// Called when the game starts or when spawned
void AWCart::BeginPlay()
{
	Super::BeginPlay();
	

}

// Called every frame
void AWCart::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);


}

void AWCart::OnLeftMouseClick_Implementation(AActor* ClickedBy)
{
	if (ACharacter* Character = Cast<ACharacter>(ClickedBy))
	{
		if (UWGrabComponent* GrabableComp = Character->FindComponentByClass<UWGrabComponent>())
		{
			GrabableComp->TryGrab();
			UE_LOG(LogTemp, Warning, TEXT("GrabComponent->TryGrab() On"));
		}
		if (AWCharacter* WChar = Cast<AWCharacter>(Character))
		{
			WChar->Server_RequestPushCart(this);
		}
	}
}



void AWCart::OffLeftMouseClick_Implementation(AActor* ClickedBy)
{
	UE_LOG(LogTemp, Warning, TEXT("EndPush"));
	if (UWPushableComponent* PushComp = FindComponentByClass<UWPushableComponent>())
	{
		PushComp->EndPush();
	}

	if (ACharacter* Character = Cast<ACharacter>(ClickedBy))
	{
		if (UWGrabComponent* PlayerGrabComp = Character->FindComponentByClass<UWGrabComponent>())
		{
			PlayerGrabComp->PutGrab();
		}
	}
}

bool AWCart::CanBeGrabbed_Implementation() const
{
	return true;
}

bool AWCart::CanBePushed_Implementation() const
{
	return false;
}