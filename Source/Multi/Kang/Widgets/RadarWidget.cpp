// Fill out your copyright notice in the Description page of Project Settings.


#include "RadarWidget.h"

void URadarWidget::NativeConstruct()
{
    Super::NativeConstruct();

    UIRadius = 100.0f;
    DistanceScale = 0.05f;
   
}

void URadarWidget::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);


}

FVector URadarWidget::CalculateForRendering(FVector TransPointVector, FVector TargetPointVector)
{
    if (WidgetOwner)
    {
        TransPointVector = TransPointVector.RotateAngleAxis(-(WidgetOwner->GetActorRotation().Yaw), FVector(0, 0, 1));
        TargetPointVector = TargetPointVector.RotateAngleAxis(-(WidgetOwner->GetActorRotation().Yaw), FVector(0, 0, 1));
    }
   
    FVector ScaledTransPointVector = TransPointVector * DistanceScale;
    FVector ScaledTargetPointVector = TargetPointVector * DistanceScale;

    return ScaledTargetPointVector;
}

void URadarWidget::ChangeUIScale(float RadarDistance)
{
    DistanceScale = RadarDistance / UIRadius;
}

void URadarWidget::Rendering()
{

}
