// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Components/StaticMeshComponent.h"
#include "WCharacter.h"
#include "WPlayerState.h"
#include "WUseItemComponent.h"
#include "WGrabTargetComponent.h"
#include "WShopComponent.h"
#include "WInterface.h"
#include "WShopItemBase.generated.h"

UCLASS()
class MULTI_API AWShopItemBase : public AActor, public IWInterface
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AWShopItemBase();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

public:
	UPROPERTY(EditAnywhere, Category = "ShopItem", BlueprintReadWrite)
	FString ShopItemName;

	UPROPERTY(EditAnywhere, Category = "ShopItem", BlueprintReadWrite)
	float ShopItemPrice;

	UPROPERTY()
	AWCharacter* Char;

	UPROPERTY(EditAnywhere, Category = "ShopItem", BlueprintReadWrite)
	UStaticMeshComponent* ShopItemMesh;

	UPROPERTY()
	UWUseItemComponent* UseComp;

	UPROPERTY()
	UWGrabTargetComponent* GrabTargetComp;

	UPROPERTY()
	UWShopComponent* ShopComp;

	virtual void ApplyEffect(AWCharacter* TargetCharacter);

	virtual void OnLeftMouseClick_Implementation(AActor* ClickedBy) override;
	virtual void OffLeftMouseClick_Implementation(AActor* ClickedBy) override;
	virtual bool CanBeGrabbed_Implementation() const override;
	virtual bool CanBePushed_Implementation() const override;
};
