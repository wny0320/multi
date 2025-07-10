// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "WExtractionArea.h"
#include "Components/StaticMeshComponent.h"
#include "WExtractionButton.generated.h"

UCLASS()
class MULTI_API AWExtractionButton : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AWExtractionButton();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

public:
	UPROPERTY(EditAnywhere, Category = "Extraction", BlueprintReadWrite)
	AWExtractionArea* Area;

	UPROPERTY(EditAnywhere, Category = "Button", BlueprintReadWrite)
	UStaticMeshComponent* Button;

public:
	UFUNCTION(BlueprintCallable)
	void Interact();

	UFUNCTION(Server, Reliable)
	void Server_Interact();

};
