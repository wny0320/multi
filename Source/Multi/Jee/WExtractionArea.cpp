// Fill out your copyright notice in the Description page of Project Settings.


#include "WExtractionArea.h"
#include "WItem.h"
#include "WShopItemBase.h"
#include "WGameState.h"
#include "WGameInstance.h"
#include "WExtractComponent.h"

// Sets default values
AWExtractionArea::AWExtractionArea()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	AreaBody = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Body"));
	RootComponent = AreaBody;

	BoxCollision = CreateDefaultSubobject<UBoxComponent>(TEXT("Collision"));
	BoxCollision->SetupAttachment(RootComponent);
	BoxCollision->SetBoxExtent(FVector(85.0f, 85.0f, 60.0f));
	BoxCollision->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	BoxCollision->SetCollisionResponseToChannel(ECC_PhysicsBody, ECR_Overlap);
	BoxCollision->SetCollisionResponseToAllChannels(ECollisionResponse::ECR_Overlap);
	BoxCollision->SetGenerateOverlapEvents(true);


	AreaScreen = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Wall"));
	AreaScreen->SetupAttachment(AreaBody);
}

// Called when the game starts or when spawned
void AWExtractionArea::BeginPlay()
{
	Super::BeginPlay();

	if (BoxCollision)
	{
		BoxCollision->OnComponentBeginOverlap.AddDynamic(this, &AWExtractionArea::OnOverlapBegin);
	}
	DrawDebugBox(GetWorld(), GetActorLocation(), BoxCollision->GetScaledBoxExtent(), FColor::Red, true, 10.0f);
}

// Called every frame
void AWExtractionArea::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void AWExtractionArea::OnOverlapBegin(
	UPrimitiveComponent* OverlappedComp, 
	AActor* OtherActor,
	UPrimitiveComponent* OtherComp, 
	int32 OtherBodyIndex,
	bool bFromSweep, 
	const FHitResult& SweepResult
)
{
	UE_LOG(LogTemp, Error, TEXT("Overlap On!"));
	if (!HasAuthority()) return;

	if (AWItem* Item = Cast<AWItem>(OtherActor))
	{
		UE_LOG(LogTemp, Warning, TEXT("Item Cast Completed!"));
		if (UWCanBeSoldComponent* SellComp = Item->FindComponentByClass<UWCanBeSoldComponent>())
		{
			UE_LOG(LogTemp, Warning, TEXT("CanBeSoldComponent Find Completed!"));
			if (SellComp->bCanBeSold && !StoredItems.Contains(Item))
			{
				StoredItems.Add(Item);
				UE_LOG(LogTemp, Warning, TEXT("StoredItems Save Completed!"));
				TotalStoredPrice += Item->CurStat.CurPrice;
				UE_LOG(LogTemp, Warning, TEXT("TotalStoredPrice in Completed!"));

				UE_LOG(LogTemp, Warning, TEXT("ItemName %s / CurPrice : %.0f / TotalStoredPrice : %.0f"),
						*Item->ItemName.ToString(), Item->CurStat.CurPrice, TotalStoredPrice);
			}
		}
	}
}

void AWExtractionArea::ExecuteExtraction()
{
	if (!HasAuthority()) return;

	if (AWGameState* GS = GetWorld()->GetGameState<AWGameState>())
	{
		for (AWItem* Item : StoredItems)
		{
			if (!Item) continue;

			GS->AddExtractedMoney(Item->CurStat.CurPrice);
			Item->Destroy();
		}
	}

	StoredItems.Empty();
	TotalStoredPrice = 0.0f;
}

void AWExtractionArea::ExecuteShopping()
{
	if (!HasAuthority()) return;

	if (UWGameInstance* GI = GetWorld()->GetGameInstance<UWGameInstance>())
	{
		float TotalCost = 0.0f;

		for (AWItem* Item : StoredItems)
		{
			if (!Item) continue;

			TotalCost += Item->CurStat.CurPrice;
		}

		// 돈이 충분한지 확인
		if (GI->GetMoney() < TotalCost)
		{
			UE_LOG(LogTemp, Warning, TEXT("[Shop] Not enough money! Needed: %.0f / Current: %.0f"), TotalCost, GI->GetMoney());
			return;
		}

		// 돈 차감
		GI->DecreaseMoney(TotalCost);
		UE_LOG(LogTemp, Log, TEXT("[Shop] Purchased items for %.0f. Remaining: %.0f"), TotalCost, GI->GetMoney());

		// 아이템 사용 가능 처리
		for (AWShopItemBase* ShopItem : StoredShopItems)
		{
			if (!ShopItem || !ShopItem->UseComp) continue;

			ShopItem->UseComp->canUse = true;  // ShopItemComponent에서 구현
			UE_LOG(LogTemp, Log, TEXT("[Shop] ShopItem %s marked as usable"), *ShopItem->GetName());
		}
	}

	StoredItems.Empty();
	TotalStoredPrice = 0.0f;

}

