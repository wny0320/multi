// Fill out your copyright notice in the Description page of Project Settings.


#include "WShopComponent.h"
#include "Net/UnrealNetwork.h"
#include "GameFramework/PlayerController.h"
#include "WGameInstance.h"

// Sets default values for this component's properties
UWShopComponent::UWShopComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	SetIsReplicatedByDefault(true);
}


// Called when the game starts
void UWShopComponent::BeginPlay()
{
	Super::BeginPlay();

	// ...
	
}


// Called every frame
void UWShopComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}

//void UWShopComponent::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
//{
//	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
//	DOREPLIFETIME(UWShopComponent, ShopItems);
//}
//
//void UWShopComponent::Server_RequestPurchase_Implementation(APlayerController* Buyer, FName ItemID)
//{
//	const FShopItem* FoundItem = FindItem(ItemID);
//	if (FoundItem && Buyer)
//	{
//		ProcessPurchase(Buyer, *FoundItem);
//	}
//}
//
//bool UWShopComponent::Server_RequestPurchase_Validate(APlayerController* Buyer, FName ItemID)
//{
//	return true;
//}
//
//void UWShopComponent::ProcessPurchase(APlayerController* Buyer, const FShopItem& Item)
//{
//	UWGameInstance* GI = Cast<UWGameInstance>(GetWorld()->GetGameInstance());
//	if (GI && GI->GetMoney() >= Item.Cost)
//	{
//		GI->DecreaseMoney(Item.Cost);
//
//		Buyer->ClientMessage(FString::Printf(TEXT("구매 완료: %s"), *Item.Name));
//	}
//	else
//	{
//		Buyer->ClientMessage(TEXT("돈이 부족합니다."));
//	}
//}
//
//const FShopItem* UWShopComponent::FindItem(FName ItemID) const
//{
//	return ShopItems.FindByPredicate([&](const FShopItem& Item)
//		{
//			return Item.ID == ItemID;
//		});
//}

