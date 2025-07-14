// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "RadarWidget.generated.h"

/**
 * 
 */
UCLASS()
class MULTI_API URadarWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	virtual void NativeConstruct() override;

	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;

	UFUNCTION(BlueprintCallable)
	FVector CalculateForRendering(FVector TransPointVector, FVector TargetPointVector);

	UFUNCTION(BlueprintCallable)
	void ChangeUIScale(float RadarDistance);

	UFUNCTION(BlueprintCallable)
	void Rendering();

	UPROPERTY(EditAnywhere , Category = "UI", BlueprintReadWrite)
	AActor* WidgetOwner;

	UPROPERTY(EditAnywhere, Category = "UI", BlueprintReadWrite)
	float DistanceScale;

	UPROPERTY(EditAnywhere, Category = "UI", BlueprintReadWrite)
	float UIRadius;

	UPROPERTY(EditAnywhere, Category = "UI", BlueprintReadWrite)
	TSubclassOf<UWidget> DotWidgetClass;

};
