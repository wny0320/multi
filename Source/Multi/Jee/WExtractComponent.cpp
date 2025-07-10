// Fill out your copyright notice in the Description page of Project Settings.


#include "WExtractComponent.h"
#include "WGameState.h"

// Sets default values for this component's properties
UWExtractComponent::UWExtractComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}


// Called when the game starts
void UWExtractComponent::BeginPlay()
{
	Super::BeginPlay();

	// ...
	
}


// Called every frame
void UWExtractComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}

void UWExtractComponent::ExtractItem(AWItem* Item)
{
	if (!Item || !GetOwner()->HasAuthority()) return;

	const int32 PriceToAdd = Item->CurStat.CurPrice;

	if (AWGameState* GS = GetWorld()->GetGameState<AWGameState>())
	{
		GS->AddExtractedMoney(PriceToAdd);
	}

	Item->Destroy();
}

