// Fill out your copyright notice in the Description page of Project Settings.


#include "WGrabTargetComponent.h"

// Sets default values for this component's properties
UWGrabTargetComponent::UWGrabTargetComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}


// Called when the game starts
void UWGrabTargetComponent::BeginPlay()
{
	Super::BeginPlay();

	// GrabTarget이 지정되어 있지 않다면 자동 설정
	if (!GrabTarget)
	{
		GrabTarget = Cast<UPrimitiveComponent>(GetOwner()->GetRootComponent());

		if (!GrabTarget)
		{
			UE_LOG(LogTemp, Warning, TEXT("[WGrabTargetComponent] GrabTarget 자동 설정 실패: %s"), *GetOwner()->GetName());
		}
	}
	
}


// Called every frame
void UWGrabTargetComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}

void UWGrabTargetComponent::OnGrabbed(AActor* Grabber)
{
	/*if (AActor* Owner = GetOwner())
	{
		Owner->AttachToActor(Grabber, FAttachmentTransformRules::KeepWorldTransform);
	}*/
}

void UWGrabTargetComponent::OffGrabbed(AActor* Grabber)
{
	/*if (AActor* Owner = GetOwner())
	{
		Owner->DetachFromActor(FDetachmentTransformRules::KeepWorldTransform);
	}*/
}

UPrimitiveComponent* UWGrabTargetComponent::GetGrabTargetComponent() const
{
	return GrabTarget;
}

