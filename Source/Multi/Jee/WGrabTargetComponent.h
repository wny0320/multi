// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "WGrabTargetComponent.generated.h"


UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class MULTI_API UWGrabTargetComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UWGrabTargetComponent();

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	void OnGrabbed(AActor* Grabber);
	void OffGrabbed(AActor* Grabber);

	/** 실제 PhysicsHandle이 잡을 대상 컴포넌트 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Grab")
	UPrimitiveComponent* GrabTarget;

	/** Grab 가능한 컴포넌트 반환 함수 */
	UFUNCTION(BlueprintCallable, Category = "Grab")
	UPrimitiveComponent* GetGrabTargetComponent() const;

	/** Grab 가능한 상태인지 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Grab")
	bool IsGrabble = true;
};
