// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "ST_ShopItem.h"
#include "Net/UnrealNetwork.h"
#include "WShopComponent.generated.h"


UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class MULTI_API UWShopComponent : public UActorComponent
{
	GENERATED_BODY()

public: 
	//UPROPERTY(EditAnywhere, Category = "Shop", BlueprintReadWrite, Replicated)
	//TArray<FShopItem> ShopItems;

public:	
	// Sets default values for this component's properties
	UWShopComponent();

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

public:
	//virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
	//	
	//UFUNCTION(Server, Reliable, WithValidation)
	//void Server_RequestPurchase(APlayerController* Buyer, FName ItemID);

	//void ProcessPurchase(APlayerController* Buyer, const FShopItem& Item);

	//const FShopItem* FindItem(FName ItemID) const;


	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Buy")
	bool bCanBeBuy = true;
};
