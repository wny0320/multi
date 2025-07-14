// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Net/UnrealNetwork.h"
#include "Components/StaticMeshComponent.h"
#include "WGrabTargetComponent.h"
#include "WInterface.h"
#include "WHead.generated.h"

UCLASS()
class MULTI_API AWHead : public AActor, public IWInterface
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AWHead();

	UPROPERTY(EditAnywhere, Category = "Head", BlueprintReadWrite)
	UStaticMeshComponent* Head;

	UPROPERTY()
	UWGrabTargetComponent* GrabbedTargetActor;

	UPROPERTY(Replicated)
	AController* DeadPlayerController;

	void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

public:
	virtual void OnLeftMouseClick_Implementation(AActor* ClickedBy) override;
	virtual void OffLeftMouseClick_Implementation(AActor* ClickedBy) override;
};
