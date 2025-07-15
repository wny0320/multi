// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "PhysicsEngine/PhysicsHandleComponent.h"
#include "DrawDebugHelpers.h"
#include "Camera/CameraComponent.h"
#include "Net/UnrealNetwork.h"
#include "WPlayerState.h"
#include "WCharacter.h"
#include "WGrabTargetComponent.h"
#include "WGrabComponent.generated.h"

class AWItem;


UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class MULTI_API UWGrabComponent : public UActorComponent
{
    GENERATED_BODY()

public:
    UWGrabComponent();

protected:
    virtual void BeginPlay() override;

public:
    virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

    void TryGrab();
    void PutGrab();
    void InitStatFromCharacter(AWCharacter* InChar);

    UFUNCTION(Server, Reliable)
    void Server_TryGrab();

    UFUNCTION(Server, Reliable)
    void Server_PutGrab();

    UFUNCTION()
    void OnRep_GrabbedActor();

    UFUNCTION()
    void OnRep_GrabLocation();

    UFUNCTION()
    void OnRep_IsGrabbing();

    UFUNCTION()
    void OnRep_DrawDebugLine();

    UFUNCTION(BlueprintCallable, Category = "Grab")
    bool IsGrabbing() const;

private:
    void TraceforGrabTarget();
    void ReleaseGrab();

public:
    UPROPERTY()
    AWCharacter* Char;

    UPROPERTY()
    AWPlayerState* PlayerStat;

    UPROPERTY()
    UPhysicsHandleComponent* PhysicsHandle;

    UPROPERTY()
    UPrimitiveComponent* GrabbedComponent;

    UPROPERTY(ReplicatedUsing = OnRep_GrabLocation)
    FVector TargetGrabLocation;

    UPROPERTY(ReplicatedUsing = OnRep_IsGrabbing)
    bool bIsGrabbing = false;

    UPROPERTY(ReplicatedUsing = OnRep_GrabbedActor)
    AActor* GrabbedActor;

    UPROPERTY(ReplicatedUsing = OnRep_DrawDebugLine)
    FVector DebugLineStart;

    UPROPERTY(ReplicatedUsing = OnRep_DrawDebugLine)
    FVector DebugLineEnd;

    virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
};