// Fill out your copyright notice in the Description page of Project Settings.


#include "RadarTransceiver.h"
#include "Kismet/KismetSystemLibrary.h"
#include "RadarReceiverInterface.h"
#include "Radar.h"

// Sets default values
ARadarTransceiver::ARadarTransceiver()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	RadarHFOV = 60.0f;
	RadarVFOV = 60.0f;
	RadarDistance = 2000.0f;
	CurRadarAngle.Yaw = 0.0f;
	RadarChannel = 0;

	
}

void ARadarTransceiver::SwitchOn(bool RadiateOn)
{
	if (RadiateOn)
	{
		GetWorld()->GetTimerManager().SetTimer(RadarTimerHandle, this, &ARadarTransceiver::Radiate, 1.0f / 360.0f, true);
	}

	else
	{
		GetWorld()->GetTimerManager().ClearTimer(RadarTimerHandle);
	}
}

void ARadarTransceiver::ScanOnce()
{
	Radiate360Once();
}

void ARadarTransceiver::SendResultToReceiver(TArray<FRadarScanInfo> ScanResult)
{
	if (ConnectedRadar.IsValid())
	{
		ARadar* TargetReceiver = ConnectedRadar.Get();

		if (TargetReceiver && TargetReceiver->Implements<URadarReceiverInterface>())
		{
			IRadarReceiverInterface::Execute_ReceiveResult(TargetReceiver, ScanResult);
		}
	}
}

void ARadarTransceiver::Radiate()
{
	FVector Origin = GetActorLocation();
	FRotator BaseRot = GetActorRotation();

	int NumVertical = FMath::FloorToInt(RadarVFOV);

	float MinDistance = TNumericLimits<float>::Max();
	FRadarScanInfo ClosestHitInfo;
	bool bFoundHit = false;

	for (int v = 0; v < NumVertical; v = v + 2)
	{
		float Pitch = v; // 위에서 아래로

		float Yaw = CurRadarAngle.Yaw;

		FRotator RayRot = BaseRot + FRotator(Pitch, Yaw, 0);
		FVector Direction = RayRot.Vector();
		FVector End = Origin + Direction * RadarDistance;

		FHitResult Hit;

		bool bHit = GetWorld()->LineTraceSingleByObjectType(
			Hit,
			Origin,
			End,
			RadarTargetParams,
			Params
		);

		FColor LineColor = bHit ? FColor::Red : FColor::Green;
		DrawDebugLine(GetWorld(), Origin, End, LineColor, false, 1.0f / RadarHFOV, 0, 1.0f);

		if (bHit && Hit.Distance < MinDistance)
		{
			MinDistance = Hit.Distance;
			bFoundHit = true;
			ClosestHitInfo.TargetName = Hit.GetActor() ? Hit.GetActor()->GetName() : TEXT("None");
			ClosestHitInfo.TargetDistance = Hit.Distance;
			ClosestHitInfo.TargetDirection = (Hit.ImpactPoint - Origin).GetSafeNormal();
			ClosestHitInfo.TargetLocation = Hit.ImpactPoint;
			ClosestHitInfo.TransceiverLocation = Origin;
			ClosestHitInfo.RadarDistance = RadarDistance;
			ClosestHitInfo.TargetRelativeLocation = (Hit.ImpactPoint - Origin) / RadarDistance;

		}
	}

	if (bFoundHit && ConnectedRadar.IsValid())
	{
		TArray<FRadarScanInfo> ClosestResult;
		ClosestResult.Add(ClosestHitInfo);
		SendResultToReceiver(ClosestResult);
	}

	CurRadarAngle.Yaw = FMath::Fmod(CurRadarAngle.Yaw + 2.0f, 360.0f);
}


void ARadarTransceiver::Radiate360Once()
{
	FVector Origin = GetActorLocation();
	FRotator BaseRot = GetActorRotation();

	int NumVertical = FMath::FloorToInt(RadarVFOV);

	TArray<FRadarScanInfo> CurrentScanResults;

	for (int h = 0; h < 360; h += 2)
	{
		//bool bSkipToNextH = false;

		for (int v = 0; v < NumVertical; v += 4)
		{

			FRotator RayRot = BaseRot + FRotator(v, h, 0);
			FVector Direction = RayRot.Vector();
			FVector End = Origin + Direction * RadarDistance;

			FHitResult Hit;

			bool bHit = GetWorld()->LineTraceSingleByObjectType(
				Hit,
				Origin,
				End,
				RadarTargetParams,
				Params
			);

			FColor LineColor = bHit ? FColor::Red : FColor::Green;
			DrawDebugLine(GetWorld(), Origin, End, LineColor, false, 1.0f / 30.0f, 0, 1.0f);

			if (bHit)
			{
				FRadarScanInfo HitInfo;
				HitInfo.TargetName = Hit.GetActor() ? Hit.GetActor()->GetName() : TEXT("None");
				HitInfo.TargetDistance = Hit.Distance;
				HitInfo.TargetDirection = (Hit.ImpactPoint - Origin).GetSafeNormal();
				HitInfo.TargetLocation = Hit.ImpactPoint;
				HitInfo.TransceiverLocation = Origin;
				HitInfo.RadarDistance = RadarDistance;
				HitInfo.TargetRelativeLocation = (Hit.ImpactPoint - Origin) / RadarDistance;

				CurrentScanResults.Add(HitInfo);

				//bSkipToNextH = true;
			}

		}

		//if (bSkipToNextH)
			//continue;
	}
	if (ConnectedRadar.IsValid())
	{
		SendResultToReceiver(CurrentScanResults);
	}
}


// Called when the game starts or when spawned
void ARadarTransceiver::BeginPlay()
{
	Super::BeginPlay();
	
	Params.AddIgnoredActor(GetOwner());

	for (auto Channel : TraceChannels)
	{
		RadarTargetParams.AddObjectTypesToQuery(Channel);
	}
}

// Called every frame
void ARadarTransceiver::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (RadarSwitch == true)
	{

		//RadiateByDegreeStep(RadarDistance, RadarHFOV, RadarVFOV);
	}
}

