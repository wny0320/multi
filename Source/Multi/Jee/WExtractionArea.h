// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"
#include "WItem.h"
#include "WShopItemBase.h"
#include "WCanBeSoldComponent.h"
#include "WShopComponent.h"
#include "WExtractionArea.generated.h"

UCLASS()
class MULTI_API AWExtractionArea : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AWExtractionArea();

	UPROPERTY(EditAnywhere, Category = "Collision", BlueprintReadWrite)
	UBoxComponent* BoxCollision;

	UPROPERTY(EditAnywhere, Category = "Collision", BlueprintReadWrite)
	UStaticMeshComponent* AreaBody;

	UPROPERTY(EditAnywhere, Category = "Collision", BlueprintReadWrite)
	UStaticMeshComponent* AreaScreen;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Extraction")
	TArray<AWItem*> StoredItems;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "ShopItem")
	TArray<AWShopItemBase*> StoredShopItems;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Extraction")
	float TotalStoredItemPrice = 0.0f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Extraction")
	float TotalStoredShopItemPrice = 0.0f;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

public:
	UFUNCTION()
	void OnOverlapBegin(
		UPrimitiveComponent* OverlappedComp, 
		AActor* OtherActor,
		UPrimitiveComponent* OtherComp, 
		int32 OtherBodyIndex,
		bool bFromSweep, 
		const FHitResult& SweepResult
	);

	UFUNCTION(BlueprintCallable)
	void ExecuteExtraction();

	UFUNCTION(BlueprintCallable)
	void ExecuteShopping();

};
