// Fill out your copyright notice in the Description page of Project Settings.
#define Grabbalbe ECC_EngineTraceChannel1

#include "WCart.h"


// Sets default values
AWCart::AWCart()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	CartBody = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("CartBody"));
	CartBody->SetSimulatePhysics(true);
	CartBody->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
	RootComponent = CartBody;

	CartCollision = CreateDefaultSubobject<UBoxComponent>(TEXT("CartCollision"));
	CartCollision->SetupAttachment(CartBody);
	CartCollision->SetBoxExtent(FVector(135.0f, 110.0f, 15.0f));

	//CartBody->SetCollisionObjectType(Grabbalbe);
	//CartBody->SetCollisionResponseToAllChannels(ECR_Block);
	CartBody->BodyInstance.bUseCCD = true;
	CartBody->BodyInstance.SetCollisionProfileName("PhysicsActor");

	CartBody->SetMassOverrideInKg(NAME_None, 50.f);
	CartBody->SetLinearDamping(1.0f);
	CartBody->SetAngularDamping(2.0f);

	PushableComp = CreateDefaultSubobject<UWPushableComponent>(TEXT("PushableComponent"));
	GrabTargetComp = CreateDefaultSubobject<UWGrabTargetComponent>(TEXT("GrabTargetComp"));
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

