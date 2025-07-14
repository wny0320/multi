// Fill out your copyright notice in the Description page of Project Settings.


#include "Radar.h"

// Sets default values
ARadar::ARadar()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	ReceiveDistance = 2000.0f;
	RadarScanSpeed = 0.2f;
	RadarScanStartTime = 0.0f;
}

void ARadar::SetupTransceiver()
{
	ARadarTransceiver* NewTransceiver = GetWorld()->SpawnActor<ARadarTransceiver>(TransceiverClass, GetActorLocation(), GetActorRotation());
	if (NewTransceiver)
	{
		NewTransceiver->ConnectedRadar = this;
	}
}

float ARadar::RenderingScanResult(float time, float angle)
{
	return angle;
}

void ARadar::RadarOn()
{
	RadarScanStartTime = GetWorld()->GetTimeSeconds();
	bIsRadarActive = true;



}

TArray<FAngleAndHit> ARadar::SortTargetListByAngle(const TArray<FRadarScanInfo>& ScanResult)
{
	const FVector RadarForward = GetActorForwardVector();
	const FVector RadarRight = GetActorRightVector();
	const FVector RadarLocation = GetActorLocation();

	TArray<FAngleAndHit> SortedHits;

	for (const FRadarScanInfo& Hit : ScanResult)
	{
		FVector TargetRelativePoint = Hit.TargetLocation - RadarLocation;
		TargetRelativePoint.Z = 0;
		TargetRelativePoint.Normalize();

		float AngleRad = FMath::Acos(FVector::DotProduct(RadarForward, TargetRelativePoint));
		float AngleDeg = FMath::RadiansToDegrees(AngleRad);
		
		if (FVector::CrossProduct(RadarForward, TargetRelativePoint).Z < 0)
		{
			AngleDeg = 360.0f - AngleDeg;
		}

		FAngleAndHit Item;
		Item.Angle = AngleDeg;
		Item.Hit = Hit;

		SortedHits.Add(Item);
	}

	SortedHits.Sort([](const FAngleAndHit& A, const FAngleAndHit& B)
		{
			return A.Angle < B.Angle;
		});

	return SortedHits;
}



void ARadar::ReceiveResult_Implementation(const TArray<FRadarScanInfo>& ScanResult)
{
	SortTargetListByAngle(ScanResult);
}

// Called when the game starts or when spawned
void ARadar::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void ARadar::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (bIsRadarActive)
	{
		Elapsed = GetWorld()->GetTimeSeconds() - RadarScanStartTime;
		curRadarAngle = FMath::Fmod(Elapsed * RadarScanSpeed, 1.0f) * 360.0f;

		RenderingScanResult(Elapsed, curRadarAngle);
	}

}

