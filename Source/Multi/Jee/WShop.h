// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"
#include "WShopComponent.h"
#include "WShop.generated.h"

UCLASS()
class MULTI_API AWShop : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AWShop();

	UPROPERTY(EditAnywhere, Category = "Shop", BlueprintReadWrite)
	UStaticMeshComponent* ShopBody;

	UPROPERTY(VisibleAnywhere)
	UWShopComponent* ShopComponent;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;
};
