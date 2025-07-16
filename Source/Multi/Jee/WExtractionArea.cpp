// Fill out your copyright notice in the Description page of Project Settings.


#include "WExtractionArea.h"
#include "WItem.h"
#include "WShopItemBase.h"
#include "WGameState.h"
#include "WGameInstance.h"
#include "WPlayerController.h"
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
	//DrawDebugBox(GetWorld(), GetActorLocation(), BoxCollision->GetScaledBoxExtent(), FColor::Red, true, 10.0f);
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
	if (!HasAuthority()) return;

	if (AWItem* Item = Cast<AWItem>(OtherActor))
	{
		if (UWCanBeSoldComponent* SellComp = Item->FindComponentByClass<UWCanBeSoldComponent>())
		{
			if (SellComp->bCanBeSold && !StoredItems.Contains(Item))
			{
				StoredItems.Add(Item);
				TotalStoredItemPrice += Item->CurStat.CurPrice;
			}
		}
	}

	if (AWShopItemBase* ShopItem = Cast<AWShopItemBase>(OtherActor))
	{
		if (UWShopComponent* ShopComp = ShopItem->FindComponentByClass<UWShopComponent>())
		{
			if (ShopComp->bCanBeBuy && !StoredShopItems.Contains(ShopItem))
			{
				StoredShopItems.Add(ShopItem);
				TotalStoredShopItemPrice += ShopItem->ShopItemPrice;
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

			if (Item->bAlreadyExtracted)
			{
				UE_LOG(LogTemp, Warning, TEXT("Already Extract Item: %s"), *Item->GetName());
				continue;
			}

			// 추출 처리
			Item->bAlreadyExtracted = true;

			GS->AddExtractedMoney(Item->CurStat.CurPrice);
			Item->Destroy();
			
		}
		StoredShopItems.Empty();
		TotalStoredItemPrice = 0.0f;
	}

	
}

void AWExtractionArea::ExecuteShopping()
{
	if (!HasAuthority()) 
	{
		UE_LOG(LogTemp, Error, TEXT("[Shop] ExecuteShopping called on non-authority (client?)"));
		return;
	}

	if (UWGameInstance* GI = GetWorld()->GetGameInstance<UWGameInstance>())
	{
		float TotalCost = 0.0f;

		for (AWShopItemBase* ShopItem : StoredShopItems)
		{
			if (!ShopItem) continue;

			UE_LOG(LogTemp, Warning, TEXT("Total Cost Increase"));
			TotalCost += ShopItem->ShopItemPrice;
		}

	

		// 돈 차감
		for (FConstPlayerControllerIterator It = GetWorld()->GetPlayerControllerIterator(); It; ++It)
		{
			if (AWPlayerController* PC = Cast<AWPlayerController>(It->Get()))
			{
				if (AWPlayerState* PS = PC->GetPlayerState<AWPlayerState>())
				{
					if (PS->PlayerMoney >= TotalCost)
					{
						PS->Server_DecreaseMoney(TotalCost);
						PC->UpdatePlayerMoneyUI();
						// 아이템 사용 처리도 이때
					}
					else
					{
						UE_LOG(LogTemp, Warning, TEXT("Player %s has insufficient funds."), *PC->GetName());
					}
				}
			}
		}
		//UE_LOG(LogTemp, Log, TEXT("[Shop] Purchased items for %.0f. Remaining: %.0f"), TotalCost, PS->PlayerMoney);

		UWorld* World = GetWorld();
		if (!World) return;

		for (FConstPlayerControllerIterator It = World->GetPlayerControllerIterator(); It; ++It)
		{
			if (AWPlayerController* PC = Cast<AWPlayerController>(It->Get()))
			{
				PC->UpdatePlayerMoneyUI();  //  UI 갱신
			}
		}

		// 아이템 사용 가능 처리
		for (AWShopItemBase* ShopItem : StoredShopItems)
		{
			if (!ShopItem || !ShopItem->UseComp) continue;

			ShopItem->UseComp->canUse = true;  // ShopItemComponent에서 구현
			UE_LOG(LogTemp, Log, TEXT("[Shop] ShopItem %s marked as usable"), *ShopItem->GetName());
		}
	}

	StoredShopItems.Empty();
	TotalStoredShopItemPrice = 0.0f;

}

