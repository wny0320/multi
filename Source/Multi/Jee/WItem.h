// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Components/StaticMeshComponent.h"
#include "Components/SphereComponent.h"
#include "WGrabTargetComponent.h"
#include "WCanBeSoldComponent.h"
#include "Net/UnrealNetwork.h"
#include "ST_ItemCurStat.h"
#include "ST_ItemStat.h"
#include "WInterface.h"
#include "WItem.generated.h"

class UWGrabComponent;

UCLASS()
class MULTI_API AWItem : public AActor, public IWInterface
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AWItem();

	UPROPERTY(EditAnywhere, Category = "Item", BlueprintReadWrite)
	UStaticMeshComponent* Mesh;

	UPROPERTY(EditAnywhere, Category = "Grab", BlueprintReadWrite)
	UWGrabTargetComponent* GrabTargetComp;

	UPROPERTY(EditAnywhere, Category = "Sold", BlueprintReadWrite)
	UWCanBeSoldComponent* CanBeSoldComponent;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

public:
	UPROPERTY(EditAnywhere, Category = "Stat", BlueprintReadWrite, Replicated)
	FName ItemName;

	UPROPERTY(EditAnywhere, Category = "Stat", BlueprintReadWrite, Replicated)
	FST_ItemStat Stat;

	UPROPERTY(EditAnywhere, Category = "Stat", BlueprintReadWrite, Replicated)
	FST_ItemCurStat CurStat;

	UPROPERTY(EditAnywhere, Category = "Stat", BlueprintReadWrite, Replicated)
	UDataTable* DT_Item;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Extraction")
	bool bAlreadyExtracted = false;

public:
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
	virtual void OnLeftMouseClick_Implementation(AActor* ClickedBy) override;
	virtual void OffLeftMouseClick_Implementation(AActor* ClickedBy) override;
	virtual bool CanBeGrabbed_Implementation() const override;
	virtual bool CanBePushed_Implementation() const override;
};
