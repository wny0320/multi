// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Components/StaticMeshComponent.h"
#include "Components/BoxComponent.h"
#include "WSpawnZone.generated.h"

UCLASS()
class MULTI_API AWSpawnZone : public AActor
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	AWSpawnZone();

public:
	UPROPERTY(EditAnywhere, Category = "SpawnZone", BlueprintReadWrite)
	UStaticMeshComponent* Zone;

	UPROPERTY(EditAnywhere, Category = "SpawnZoneCollision", BlueprintReadWrite)
	UBoxComponent* ZoneCollision;



protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;

public:
	UFUNCTION()
	void OnZoneOverlap(
		UPrimitiveComponent* OverlappedComp,
		AActor* OtherActor,
		UPrimitiveComponent* OtherComp,
		int32 OtherBodyIndex,
		bool bFromSweep,
		const FHitResult& SweepResult
	);
};
