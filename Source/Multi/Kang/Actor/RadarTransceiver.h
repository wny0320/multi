// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "RadarTransceiver.generated.h"

class ARadar;

USTRUCT(BlueprintType)
struct FRadarScanInfo
{
	GENERATED_BODY()

	// 충돌된 액터 이름 (디버깅용)
	UPROPERTY(BlueprintReadWrite)
	FString TargetName;

	// 충돌 지점까지의 거리
	UPROPERTY(BlueprintReadWrite)
	float TargetDistance;

	// 충돌 방향 (단위 벡터)
	UPROPERTY(BlueprintReadWrite)
	FVector TargetDirection;

	// 충돌된 액터의 월드 위치 (단위 벡터)
	UPROPERTY(BlueprintReadWrite)
	FVector TargetLocation;

	//self 액터의 월드 위치
	UPROPERTY(BlueprintReadWrite)
	FVector TransceiverLocation;

	// 탐색한 거리
	UPROPERTY(BlueprintReadWrite)
	float RadarDistance;

	//탐색한 거리의 백분위에 해당하는 상대 위치
	FVector TargetRelativeLocation;

};

UCLASS()
class MULTI_API ARadarTransceiver : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ARadarTransceiver();

	UPROPERTY(EditAnywhere, Category = "RadarSystem", BlueprintReadWrite)
	TWeakObjectPtr<ARadar> ConnectedRadar;

	UPROPERTY(EditAnywhere, Category = "RadarSystem", BlueprintReadWrite)
	TSoftObjectPtr<AActor> ReceiverActor;

	UPROPERTY(EditAnywhere, Category = "RadarOption", BlueprintReadWrite)
	bool RadarSwitch = false;

	UPROPERTY(EditAnywhere, Category = "RadarOption", BlueprintReadWrite)
	TArray<TEnumAsByte<ECollisionChannel>> TraceChannels;

	UPROPERTY(EditAnywhere, Category = "RadarOption", BlueprintReadWrite)
	float RadarHFOV;

	UPROPERTY(EditAnywhere, Category = "RadarOption", BlueprintReadWrite)
	float RadarVFOV;

	UPROPERTY(EditAnywhere, Category = "RadarOption", BlueprintReadWrite)
	float RadarDistance;

	UPROPERTY(EditAnywhere, Category = "RadarOption", BlueprintReadWrite)
	uint8 RadarChannel;

	UPROPERTY(EditAnywhere, Category = "RadarOption", BlueprintReadWrite)
	bool ShowDebugLine = true;

	UFUNCTION(BlueprintCallable)
	void SwitchOn(bool RadiateOn);

	UFUNCTION(BlueprintCallable)
	void ScanOnce();

	UFUNCTION(BlueprintCallable)
	void SendResultToReceiver(TArray<FRadarScanInfo> ScanResult);

	void Radiate();

	void Radiate360Once();

	FCollisionObjectQueryParams RadarTargetParams;

	FCollisionQueryParams Params;

	FRotator CurRadarAngle;

	FTimerHandle RadarTimerHandle;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

};
