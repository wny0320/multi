// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "RadarTransceiver.h"
#include "RadarReceiverInterface.h"
#include "Radar.generated.h"

USTRUCT(BlueprintType)
struct FAngleAndHit
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadWrite)
	float Angle;

	UPROPERTY(BlueprintReadWrite)
	FRadarScanInfo Hit;
};

UCLASS()
class MULTI_API ARadar : public AActor, public IRadarReceiverInterface
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ARadar();

	UPROPERTY(EditAnywhere, Category = "RadarPart", BlueprintReadWrite)
	TSubclassOf<ARadarTransceiver> TransceiverClass;

	UPROPERTY(EditAnywhere, Category = "RadarOption", BlueprintReadWrite)
	float ReceiveDistance;

	UPROPERTY(EditAnywhere, Category = "RadarOption", BlueprintReadWrite)
	float RadarScanSpeed;

	UPROPERTY(EditAnywhere, Category = "RadarOption", BlueprintReadWrite)
	float RadarScanStartTime;

	bool bIsRadarActive;

	float Elapsed;

	float curRadarAngle;

	UFUNCTION(BlueprintCallable)
	void SetupTransceiver();

	UFUNCTION(BlueprintCallable)
	float RenderingScanResult(float Elapsed, float AngleDeg);

	UFUNCTION(BlueprintCallable)
	void RadarOn();

	UFUNCTION(BlueprintCallable)
	TArray<FAngleAndHit> SortTargetListByAngle(const TArray<FRadarScanInfo>& ScanResult);

	virtual void ReceiveResult_Implementation(const TArray<FRadarScanInfo>& ScanResult) override;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;


};
