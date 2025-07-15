// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"
#include "PhysicsEngine/PhysicsHandleComponent.h"
#include "WPlayerState.h"
#include "WCharacter.h"
#include "WPushableComponent.h"
#include "WInterface.h"
#include "WCart.generated.h"

class UWGrabTargetComponent;
class UWGrabComponent;


UCLASS()
class MULTI_API AWCart : public AActor, public IWInterface
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AWCart();

	UPROPERTY(EditAnywhere, Category = "CartCollision", BlueprintReadWrite)
	UBoxComponent* CartCollision;

	UPROPERTY(EditAnywhere, Category = "CartBody", BlueprintReadWrite)
	UStaticMeshComponent* Cart;

	UPROPERTY(EditAnywhere, Category = "Pushable", BlueprintReadWrite)
	UWGrabComponent* GrabComp;
	UPROPERTY(EditAnywhere, Category = "Pushable", BlueprintReadWrite)
	UWGrabTargetComponent* GrabTargetComp;
	UPROPERTY(EditAnywhere, Category = "Pushable", BlueprintReadWrite)
	UWPushableComponent* PushableComp;

	

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

public:

	virtual void OnLeftMouseClick_Implementation(AActor* ClickedBy) override;

	virtual void OffLeftMouseClick_Implementation(AActor* ClickedBy) override;

	virtual bool CanBeGrabbed_Implementation() const override;
	virtual bool CanBePushed_Implementation() const override;
};
