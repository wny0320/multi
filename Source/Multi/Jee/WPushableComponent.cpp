// Fill out your copyright notice in the Description page of Project Settings.


#include "WPushableComponent.h"
#include "Net/UnrealNetwork.h"
#include "Camera/CameraComponent.h"
#include "WGrabComponent.h"

// Sets default values for this component's properties
UWPushableComponent::UWPushableComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	SetIsReplicatedByDefault(true);
    bShouldPush = false;

    Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
}

// Called when the game starts
void UWPushableComponent::BeginPlay()
{
	Super::BeginPlay();

	
	
}
void UWPushableComponent::InitFromCharacter(AWCharacter* InChar)
{
    Char = InChar;
    if (Char)
    {
        Camera = Char->Camera;
        if (!Camera)
        {
            UE_LOG(LogTemp, Error, TEXT("[PushableComponent] Char는 있음! 하지만 Camera는 nullptr임"));
        }
        else
        {
            UE_LOG(LogTemp, Warning, TEXT("[PushableComponent] Char, Camera 초기화 성공!"));
        }
    }
    else
    {
        UE_LOG(LogTemp, Error, TEXT("[PushableComponent] Char 자체가 nullptr임"));
    }
}


// Called every frame
void UWPushableComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
    Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

    if (!Char || !Char->Camera)
    {
        //UE_LOG(LogTemp, Error, TEXT("[PushableComponent] Char 또는 Camera가 nullptr입니다."));
        return;
    }

    if (bShouldPush && GetOwnerRole() == ROLE_Authority)
    {
        if (AActor* Owner = GetOwner())
        {
            //FVector Direction = (PushTarget - Owner->GetActorLocation()).GetSafeNormal();
            FVector ForwardDir = Char->Camera->GetForwardVector();
            FVector Force = ForwardDir * PushForce;
            Owner->AddActorWorldOffset(Force * DeltaTime, true);
        }
    }

}

void UWPushableComponent::BeginPush(const FVector& TargetLocation)
{
    PushTarget = TargetLocation;
    bShouldPush = true;

    if (GetOwnerRole() < ROLE_Authority)
    {
        Server_PushTowards(TargetLocation);
    }
}

void UWPushableComponent::EndPush()
{
    bShouldPush = false;

    if (Char)
    {
        if (UWGrabComponent* GrabComp = Char->FindComponentByClass<UWGrabComponent>())
        {
            GrabComp->PutGrab(); // 이 함수는 GrabComponent 내에 구현되어 있어야 함
        }
    }
}



void UWPushableComponent::Server_PushTowards_Implementation(const FVector& TargetLocation)
{
    BeginPush(TargetLocation);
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
