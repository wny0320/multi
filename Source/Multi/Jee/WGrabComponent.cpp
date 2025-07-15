// Fill out your copyright notice in the Description page of Project Settings.
#define Grabbable ECC_GameTraceChannel1

#include "WGrabComponent.h"
#include "WItem.h"
#include "WCart.h"
#include "EngineUtils.h"
#include "Net/UnrealNetwork.h"

UWGrabComponent::UWGrabComponent()
{
    PrimaryComponentTick.bCanEverTick = true;
    SetIsReplicatedByDefault(true);
}

void UWGrabComponent::BeginPlay()
{
    Super::BeginPlay();
    InitStatFromCharacter(Cast<AWCharacter>(GetOwner()));
}

void UWGrabComponent::InitStatFromCharacter(AWCharacter* InChar)
{
    Char = InChar;
    PlayerStat = Char ? Char->GetPlayerState<AWPlayerState>() : nullptr;
    PhysicsHandle = Char ? Char->FindComponentByClass<UPhysicsHandleComponent>() : nullptr;
}

void UWGrabComponent::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
    Super::GetLifetimeReplicatedProps(OutLifetimeProps);
    DOREPLIFETIME(UWGrabComponent, bIsGrabbing);
    DOREPLIFETIME(UWGrabComponent, GrabbedActor);
    DOREPLIFETIME(UWGrabComponent, TargetGrabLocation);
    DOREPLIFETIME(UWGrabComponent, DebugLineStart);
    DOREPLIFETIME(UWGrabComponent, DebugLineEnd);
}

void UWGrabComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
    Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

    if (!Char || !Char->Camera || !PlayerStat) return;

    FVector Start = Char->Camera->GetComponentLocation();
    FVector End = Start + Char->Camera->GetForwardVector() * PlayerStat->CurStat.CurCatchRange;
    TargetGrabLocation = End;

    if (!GrabbedActor) return;

    if (!GrabbedActor->FindComponentByClass<UWGrabTargetComponent>()) return;
    if (GetOwner()->HasAuthority())
    {
        if (PhysicsHandle && GrabbedComponent)
        {
            PhysicsHandle->SetTargetLocationAndRotation(TargetGrabLocation, FRotator::ZeroRotator);
            // UE_LOG(LogTemp, Warning, TEXT("[SERVER Tick] GrabbedComponent: %s"), PhysicsHandle->GrabbedComponent ? *PhysicsHandle->GrabbedComponent->GetName() : TEXT("None"));
        }
    }
}

void UWGrabComponent::TryGrab()
{
    if (GetOwner()->HasAuthority())
    {
        TraceforGrabTarget();
    }
    else
    {
        Server_TryGrab();
    }
}

void UWGrabComponent::PutGrab()
{
    if (!bIsGrabbing || !GrabbedActor || !GrabbedComponent)
    {
        UE_LOG(LogTemp, Warning, TEXT("PutGrab 실패: 조건 불충분"));
        return;
    }
    if (GetOwner()->HasAuthority())
    {
        UE_LOG(LogTemp, Warning, TEXT("PutGrab"));
        ReleaseGrab();
    }
    else
    {
        Server_PutGrab();
    }
}

void UWGrabComponent::Server_TryGrab_Implementation()
{
    TraceforGrabTarget();
}

void UWGrabComponent::Server_PutGrab_Implementation()
{
    ReleaseGrab();
}

void UWGrabComponent::TraceforGrabTarget()
{
    if (!Char || !Char->Camera || !PlayerStat)
    {
        return;
    }

    FVector Start = Char->Camera->GetComponentLocation();
    FVector End = Start + Char->Camera->GetForwardVector() * PlayerStat->CurStat.CurCatchRange;

    DrawDebugLine(GetWorld(), Start, End, FColor::Green, false, 1.0f, 0, 0.2f);

    FHitResult Hit;
    FCollisionObjectQueryParams TargetParam;
    FCollisionQueryParams Params;
    TargetParam.AddObjectTypesToQuery(Grabbable);
    Params.AddIgnoredActor(GetOwner());
   


    if (GetWorld()->LineTraceSingleByObjectType(Hit, Start, End, TargetParam, Params))
    {
        

        AActor* HitActor = Hit.GetActor();
        if (!HitActor) return;

        UWGrabTargetComponent* Target = HitActor->FindComponentByClass<UWGrabTargetComponent>();

        UPrimitiveComponent* HitComp = Cast<UPrimitiveComponent>(Hit.GetComponent());

        UE_LOG(LogTemp, Warning, TEXT("HitActor: %s"), HitActor ? *HitActor->GetName() : TEXT("null"));
        UE_LOG(LogTemp, Warning, TEXT("HitComp: %s"), HitComp ? *HitComp->GetName() : TEXT("null"));

        HitComp->GetCenterOfMass();
        HitComp->SetSimulatePhysics(true);
        UE_LOG(LogTemp, Warning, TEXT("SimulatePhysics: %s"), HitComp->IsSimulatingPhysics() ? TEXT("YES") : TEXT("NO"));

        PhysicsHandle->GrabComponentAtLocationWithRotation(
            HitComp,
            NAME_None,
            HitComp->GetComponentLocation(),
            HitComp->GetComponentRotation()
        );
        UE_LOG(LogTemp, Warning, TEXT("Grab 성공 여부: %s"), PhysicsHandle->GrabbedComponent ? TEXT("YES") : TEXT("NO"));

        GrabbedActor = HitActor;
        GrabbedComponent = HitComp;
        TargetGrabLocation = HitComp->GetComponentLocation();
        bIsGrabbing = true;

        if (AWCart* Cart = Cast<AWCart>(HitActor))
        {
            if (UWPushableComponent* PushComp = Cart->FindComponentByClass<UWPushableComponent>())
            {
                PushComp->InitFromCharacter(Char);
                PushComp->bShouldPush = true;

                UE_LOG(LogTemp, Warning, TEXT("[Grab] PushComp InitFromCharacter 호출됨!"));
            }
        }
    }

}
void UWGrabComponent::ReleaseGrab()
{
    if (!PhysicsHandle)
    {
        UE_LOG(LogTemp, Warning, TEXT("[ReleaseGrab] PhysicsHandle is null"));
        return;
    }

    if (PhysicsHandle && PhysicsHandle->GrabbedComponent)
    {
        UE_LOG(LogTemp, Warning, TEXT("[ReleaseGrab] Releasing: %s"), *PhysicsHandle->GrabbedComponent->GetName());

        PhysicsHandle->GrabbedComponent->SetSimulatePhysics(true);
        PhysicsHandle->ReleaseComponent();
        GrabbedComponent = nullptr;
        bIsGrabbing = false;
    }
    else
    {
        UE_LOG(LogTemp, Warning, TEXT("[ReleaseGrab] No component grabbed."));
    }
}

void UWGrabComponent::OnRep_GrabbedActor()
{
    if (!GetOwner()->HasAuthority() && GrabbedActor && PhysicsHandle)
    {
        if (UPrimitiveComponent* TargetComp = GrabbedActor->FindComponentByClass<UPrimitiveComponent>())
        {
            GrabbedComponent = TargetComp;
            TargetComp->SetSimulatePhysics(false);
            PhysicsHandle->GrabComponentAtLocationWithRotation(TargetComp, NAME_None, TargetGrabLocation, FRotator::ZeroRotator);
        }
    }
}

void UWGrabComponent::OnRep_GrabLocation()
{
    if (!GetOwner()->HasAuthority() && GrabbedActor && PhysicsHandle && PhysicsHandle->GrabbedComponent)
    {
        PhysicsHandle->SetTargetLocationAndRotation(TargetGrabLocation, FRotator::ZeroRotator);
    }
}

void UWGrabComponent::OnRep_IsGrabbing()
{
    if (!PhysicsHandle || !Char || !Char->Camera) return;

    if (bIsGrabbing && GrabbedComponent)
    {
        GrabbedComponent->SetSimulatePhysics(true);
        PhysicsHandle->GrabComponentAtLocationWithRotation(
            GrabbedComponent,
            NAME_None,
            TargetGrabLocation,
            FRotator::ZeroRotator
        );
    }
    else
    {
        if (PhysicsHandle->GrabbedComponent)
        {
            PhysicsHandle->ReleaseComponent();
        }
    }
}

void UWGrabComponent::OnRep_DrawDebugLine()
{
#if !(UE_BUILD_SHIPPING)
    DrawDebugLine(GetWorld(), DebugLineStart, DebugLineEnd, FColor::Green, false, 1.5f, 0, 2.0f);
#endif
}

bool UWGrabComponent::IsGrabbing() const
{
    return bIsGrabbing && GrabbedActor && GrabbedComponent && PhysicsHandle && PhysicsHandle->GrabbedComponent;
}

