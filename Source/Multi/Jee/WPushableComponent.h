// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Net/UnrealNetwork.h"
#include "WCharacter.h"
#include "WInterface.h"
#include "WPushableComponent.generated.h"

class AWCart;

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class MULTI_API UWPushableComponent : public UActorComponent, public IWInterface
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UWPushableComponent();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pushable")
	float PushForce = 10000.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Cart")
	AWCart* Cart;

	UPROPERTY()
	AWCharacter* Char;


	void BeginPush(const FVector& TargetLocation);
	void EndPush();


	UFUNCTION(Server, Reliable)
	void Server_PushTowards(const FVector& TargetLocation);
	void Server_PushTowards_Implementation(const FVector& TargetLocation);


	UPROPERTY(ReplicatedUsing = OnRep_TargetLocation)
	FVector ReplicatedTargetLocation;

	UFUNCTION()
	void OnRep_TargetLocation();

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:	
	UFUNCTION()
	void InitFromCharacter(AWCharacter* InChar);
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	FVector PushTarget;
	bool bShouldPush;
	UPROPERTY()
	UCameraComponent* Camera = nullptr;
};
