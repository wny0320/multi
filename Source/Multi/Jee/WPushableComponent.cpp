// Fill out your copyright notice in the Description page of Project Settings.


#include "WPushableComponent.h"
#include "Net/UnrealNetwork.h"

// Sets default values for this component's properties
UWPushableComponent::UWPushableComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	SetIsReplicatedByDefault(true);
}

// Called when the game starts
void UWPushableComponent::BeginPlay()
{
	Super::BeginPlay();

	
	
}


// Called every frame
void UWPushableComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);


	
}

void UWPushableComponent::PushTowards(const FVector& TargetLocation)
{
    if (GetOwnerRole() == ROLE_Authority)
    {
        if (UPrimitiveComponent* RootComp = Cast<UPrimitiveComponent>(GetOwner()->GetRootComponent()))
        {
            if (RootComp->IsSimulatingPhysics())
            {
                FVector Direction = (TargetLocation - RootComp->GetComponentLocation()).GetSafeNormal();
                RootComp->AddForce(Direction * PushForce, NAME_None, true);

                ReplicatedTargetLocation = TargetLocation;
            }
        }
    }
    else
    {
        Server_PushTowards(TargetLocation);
    }
}

void UWPushableComponent::Server_PushTowards_Implementation(const FVector& TargetLocation)
{
    PushTowards(TargetLocation);
}

void UWPushableComponent::OnRep_TargetLocation()
{
    if (UPrimitiveComponent* RootComp = Cast<UPrimitiveComponent>(GetOwner()->GetRootComponent()))
    {
        FVector CurrentLoc = RootComp->GetComponentLocation();
        FVector NewLoc = FMath::VInterpTo(CurrentLoc, ReplicatedTargetLocation, GetWorld()->GetDeltaSeconds(), 6.f);
        RootComp->SetWorldLocation(NewLoc);
    }
}

void UWPushableComponent::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(UWPushableComponent, ReplicatedTargetLocation);
}
