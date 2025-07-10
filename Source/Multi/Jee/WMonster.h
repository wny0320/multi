// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "Components/CapsuleComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "Components/PrimitiveComponent.h"
#include "WCharacter.h"
#include "WMonster.generated.h"

UCLASS()
class MULTI_API AWMonster : public APawn
{
	GENERATED_BODY()

public:
	// Sets default values for this pawn's properties
	AWMonster();

public:
	UPROPERTY(EditAnywhere, Category = "Monster", BlueprintReadWrite)
	UCapsuleComponent* MonsterCollision;

	UPROPERTY(EditAnywhere, Category = "Monster", BlueprintReadWrite)
	USkeletalMeshComponent* MonsterMesh;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

public:
	UFUNCTION()
	void OnOverlapBegin(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
		UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);
};
