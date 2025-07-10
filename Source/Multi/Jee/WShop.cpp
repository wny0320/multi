// Fill out your copyright notice in the Description page of Project Settings.


#include "WShop.h"

// Sets default values
AWShop::AWShop()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	ShopBody = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("ShopBody"));
	RootComponent = ShopBody;
}

// Called when the game starts or when spawned
void AWShop::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void AWShop::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

