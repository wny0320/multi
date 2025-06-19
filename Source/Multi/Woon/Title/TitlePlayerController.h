// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "TitlePlayerController.generated.h"

class UTitleWidgetBase;
/**
 * 
 */
UCLASS()
class MULTI_API ATitlePlayerController : public APlayerController
{
	GENERATED_BODY()
	
public:
	UPROPERTY(EditAnywhere, Category = "Data", BlueprintReadWrite)
	TSubclassOf<UUserWidget> TitleWidgetClass;

	UPROPERTY(EditAnywhere, Category = "Data", BlueprintReadWrite)
	UUserWidget* TitleWidgetInstance;

	UPROPERTY(EditAnywhere, Category = "Data", BlueprintReadWrite)
	UUserWidget* ErrorWidgetInstance;

	virtual void BeginPlay() override;
};
