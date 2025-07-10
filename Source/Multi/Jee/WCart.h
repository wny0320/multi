// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"
#include "PhysicsEngine/PhysicsHandleComponent.h"
#include "WPlayerState.h"
#include "WCharacter.h"
#include "WGrabTargetComponent.h"
#include "WPushableComponent.h"
#include "WCart.generated.h"



UCLASS()
class MULTI_API AWCart : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AWCart();

	UPROPERTY(EditAnywhere, Category = "CartCollision", BlueprintReadWrite)
	UBoxComponent* CartCollision;

	UPROPERTY(EditAnywhere, Category = "CartBody", BlueprintReadWrite)
	UStaticMeshComponent* CartBody;

	UPROPERTY(EditAnywhere, Category = "Grab", BlueprintReadWrite)
	UWGrabTargetComponent* GrabTargetComp;

	UPROPERTY(EditAnywhere, Category = "Pushable", BlueprintReadWrite)
	UWPushableComponent* PushableComp;

	

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

};
