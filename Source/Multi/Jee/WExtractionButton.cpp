// Fill out your copyright notice in the Description page of Project Settings.


#include "WExtractionButton.h"
#include "EngineUtils.h"

// Sets default values
AWExtractionButton::AWExtractionButton()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	Button = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Button"));
	RootComponent = Button;
	Button->SetCollisionEnabled(ECollisionEnabled::QueryOnly);

	Button->SetCollisionResponseToAllChannels(ECR_Ignore);
	Button->SetCollisionResponseToChannel(ECC_Visibility, ECR_Block);
	Button->SetGenerateOverlapEvents(true);

}

// Called when the game starts or when spawned
void AWExtractionButton::BeginPlay()
{
	Super::BeginPlay();
	
	if (!Area)
	{
		for (TActorIterator<AWExtractionArea> It(GetWorld()); It; ++It)
		{
			Area = *It;
			UE_LOG(LogTemp, Warning, TEXT("Auto-found Extraction Area: %s"), *Area->GetName());
			break;
		}
	}
}

// Called every frame
void AWExtractionButton::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void AWExtractionButton::Interact()
{
	UE_LOG(LogTemp, Warning, TEXT("Interact() Called"));
	if (Area)
	{
		UE_LOG(LogTemp, Warning, TEXT("Calling ExecuteExtraction on Server for Area: %s"), *Area->GetName());
		Area->ExecuteExtraction();
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("Area is nullptr!"));
	}
}

void AWExtractionButton::Server_Interact_Implementation()
{
	UE_LOG(LogTemp, Warning, TEXT("Server_Interact() Called"));
	Interact();
}

