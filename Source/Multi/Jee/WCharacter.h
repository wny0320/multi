// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "Net/UnrealNetwork.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "PhysicsEngine/PhysicsHandleComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/SpotLightComponent.h"
#include "WPlayerState.h"
//#include "WPlayerController.h"
#include "WHead.h"
#include "WCharacter.generated.h"

class WGrabComponent;
class WPlayerController;

UCLASS()
class MULTI_API AWCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	AWCharacter();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

public:
	// 변수
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "State")
	bool IsRunning;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "State", ReplicatedUsing = OnRep_IsCrouching)
	bool IsCrouching;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "State", ReplicatedUsing = OnRep_IsHiding)
	bool IsHiding;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "State")
	bool IsDying;

	UPROPERTY(ReplicatedUsing = OnRep_IsDead, BlueprintReadOnly, Category = "Health")
	bool bIsDead = false;

	//UPROPERTY(ReplicatedUsing = OnRep_IsRespawned)
	//bool bIsRespawned = false;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "State", ReplicatedUsing = OnRep_IsFlashLighting)
	bool IsLighting;



	UPROPERTY(EditAnywhere, Category = "Stat")
	float StaminaConsumeRate = 10.0f;

	UPROPERTY(EditAnywhere, Category = "Stat")
	float StaminaRecoveryRate = 5.0f;



	UPROPERTY()
	AWPlayerState* PlayerStat;

	UPROPERTY(EditAnywhere, Category = "Respawn")
	TSubclassOf<AActor> Head;

	bool bHasSetPlayerStat = false;


public:
	// 함수
	UFUNCTION()
	void HandleMoveInput(const FVector2D& MoveInput);
	UFUNCTION()
	void HandleJumpInput(bool bIsJumping);
	UFUNCTION()
	void Landed(const FHitResult& Hit);
	UFUNCTION()
	void HandleSetRunInput(bool bNewRun);
	UFUNCTION()
	void HandleOnCrouchInput(bool bIsCrouch);
	UFUNCTION()
	void HandleOffCrouchInput(bool bIsCrouch);
	UFUNCTION()
	void HandleSetHideInput(bool bNewHide);
	UFUNCTION()
	void HandleMapInput(bool bIsMap);
	UFUNCTION()
	void HandleOnGrabInput(bool bIsGrab);
	UFUNCTION()
	void HandleOffGrabInput(bool bIsGrab);
	UFUNCTION()
	void HandleExtractInput(bool bIsExtract);
	UFUNCTION()
	void HandleDeath(bool bNewDead);
	UFUNCTION()
	void HandleSetFlashLightInput(bool bNewTurnLight);



	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const;

	UFUNCTION(BlueprintCallable)
	void OnHitByMonster(float Damage);
	UFUNCTION()
	void OnHitByFall(float Damage);

public:
	// 컴퍼넌트
	UPROPERTY(EditAnywhere, Category = "Spring", BlueprintReadWrite)
	USpringArmComponent* Spring;

	UPROPERTY(EditAnywhere, Category = "Camera", BlueprintReadWrite)
	UCameraComponent* Camera;

	/*UPROPERTY(EditAnywhere, Category = "DeathSpring", BlueprintReadWrite)
	USpringArmComponent* DeathSpring;

	UPROPERTY(EditAnywhere, Category = "DeathCamera", BlueprintReadWrite)
	UCameraComponent* DeathCamera;*/

	UPROPERTY(EditAnywhere, Category = "Grab", BlueprintReadWrite)
	class UWGrabComponent* GrabComponent;

	UPROPERTY(EditAnywhere, Category = "Grab", BlueprintReadWrite)
	UPhysicsHandleComponent* PhysicsHandle;

	UPROPERTY(EditAnywhere, Category = "Light", BlueprintReadWrite)
	USpotLightComponent* FlashLight;

	FTimerHandle RespawnTimerHandle;

public:
	// 네트워크
	UFUNCTION(Server, Reliable)
	void Server_SetRun(bool bNewRun);

	UFUNCTION(Server, Reliable)
	void Server_SetHide(bool bNewHide);

	UFUNCTION()
	void OnRep_IsHiding();

	UFUNCTION(Server, Reliable)
	void Server_SetCrouch(bool bNewCrouch);

	UFUNCTION()
	void OnRep_IsCrouching();

	UFUNCTION(Server, Reliable)
	void Server_SetDeath(bool bNewDead);
	UFUNCTION()
	void OnRep_IsDead();

	UFUNCTION()
	void HandleDeath_Internal();

	//UFUNCTION()
	//void OnRep_IsRespawned();

	//UFUNCTION(NetMulticast, Reliable)
	//void Multicast_SetMeshVisible(bool bVisible);

	UFUNCTION(NetMulticast, Reliable)
	void Multicast_ApplyRespawnMesh();

	UFUNCTION(Server, Reliable)
	void Server_SetFlashLight(bool bNewFlashLight);

	UFUNCTION()
	void OnRep_IsFlashLighting();

	UFUNCTION(Server, Reliable)
	void Server_RequestPushCart(AActor* TargetCart);


	void OnRep_PlayerState();

	void PossessedBy(AController* NewController);
};
