// Fill out your copyright notice in the Description page of Project Settings.


#include "WCharacter.h"
#include "Net/UnrealNetwork.h"
#include "WExtractionButton.h"
#include "WGrabComponent.h" 

// Sets default values
AWCharacter::AWCharacter()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	GetCapsuleComponent()->SetCapsuleHalfHeight(88.0f);
	GetCharacterMovement()->MaxWalkSpeed = 300.0f;

	Spring = CreateDefaultSubobject<USpringArmComponent>(TEXT("Spring"));
	Spring->TargetArmLength = 0.0f;
	Spring->SetupAttachment(GetMesh());
	Spring->bUsePawnControlRotation = true;
	
	Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
	Camera->SetupAttachment(Spring);

	DeathSpring = CreateDefaultSubobject<USpringArmComponent>(TEXT("DeathSpring"));
	DeathSpring->TargetArmLength = 1000.0f;
	DeathSpring->SetupAttachment(GetMesh());
	DeathSpring->bUsePawnControlRotation = true;

	DeathCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("DeathCamera"));
	DeathCamera->SetupAttachment(DeathSpring);

	GrabComponent = CreateDefaultSubobject<UWGrabComponent>(TEXT("GrabComponent"));
	AddOwnedComponent(GrabComponent);
	GrabComponent->PlayerStat = PlayerStat;
	GrabComponent->PhysicsHandle = PhysicsHandle;


	PhysicsHandle = CreateDefaultSubobject<UPhysicsHandleComponent>(TEXT("PhysicsHandle"));
	PhysicsHandle->SetIsReplicated(false);

	GetMesh()->SetupAttachment(GetCapsuleComponent());

	IsRunning = false;
	IsCrouching = false;
	IsHiding = false;

}

// Called when the game starts or when spawned
void AWCharacter::BeginPlay()
{
	Super::BeginPlay();

	PlayerStat = GetPlayerState<AWPlayerState>();

	if (!PhysicsHandle)
	{
		PhysicsHandle = FindComponentByClass<UPhysicsHandleComponent>();
	}

	if (GrabComponent)
	{
		GrabComponent->InitStatFromCharacter(this);
	}

}

// Called every frame
void AWCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	GetMesh()->PrimaryComponentTick.bCanEverTick = false;

	if (!PlayerStat || !IsLocallyControlled()) return;

	if (IsRunning && !IsHiding)
	{
		PlayerStat->DecreaseStamina(StaminaConsumeRate * DeltaTime);

		if (PlayerStat->CurStat.CurStamina <= 0.0f)
		{
			HandleSetRunInput(false);
		}
	}
	else
	{
		if (PlayerStat->CurStat.CurStamina < PlayerStat->Stat.Stamina)
		{
			PlayerStat->IncreaseStamina(StaminaRecoveryRate * DeltaTime);
		}
	}

}

// Called to bind functionality to input
void AWCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

}

void AWCharacter::HandleMoveInput(const FVector2D& MoveInput)
{
	if (Controller && MoveInput != FVector2D::ZeroVector)
	{
		const FRotator YawRotation(0.f, Controller->GetControlRotation().Yaw, 0.f);
		const FVector Forward = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);
		const FVector Right = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);
		AddMovementInput(Forward, MoveInput.Y);
		AddMovementInput(Right, MoveInput.X);
	}
}

void AWCharacter::HandleJumpInput(bool bIsJumping)
{
	if (bIsJumping)
	{
		Jump();
		if (AWPlayerState* PS = GetPlayerState<AWPlayerState>())
		{
			PS->CurStat.CurJumpCount++;
		}
	}
}
void AWCharacter::Landed(const FHitResult& Hit)
{
	Super::Landed(Hit);

	if (AWPlayerState* PS = GetPlayerState<AWPlayerState>())
	{
		PS->CurStat.CurJumpCount = 0;
	}
	float FallVelocityZ = GetVelocity().Z;
	float FallSpeed = FMath::Abs(FallVelocityZ);

	float DamageThreshold = 1000.0f;
	float MaxSafeFallSpeed = 300.0f;
	float MaxDamageFallSpeed = 2500.0f;
	float MaxFallDamage = 100.0f;

	if (FallSpeed > DamageThreshold)
	{
		float Alpha = FMath::Clamp((FallSpeed - MaxSafeFallSpeed) / (MaxDamageFallSpeed - MaxSafeFallSpeed), 0.0f, 1.0f);
		float Damage = Alpha * MaxFallDamage;

		UE_LOG(LogTemp, Warning, TEXT("Falling Damage: %.1f (Speed %.1f)"), Damage, FallSpeed);
		OnHitByFall(Damage);
	}
}

void AWCharacter::HandleSetRunInput(bool bNewRun)
{
	if (bNewRun && IsHiding)
	{
		return;
	}

	if (!bNewRun && IsHiding)
	{
		return;
	}

	bool bIsMoving = !GetVelocity().IsNearlyZero();

	if (bNewRun)
	{

		if (bIsMoving)
		{
			IsRunning = true;
			Server_SetRun(true);
		}

	}
	else
	{
		IsRunning = false;
		Server_SetRun(false);

	}
}

void AWCharacter::HandleOnCrouchInput(bool bIsCrouch)
{
	if (IsLocallyControlled())
	{
		Server_SetCrouch(true);
	}
	
}

void AWCharacter::HandleOffCrouchInput(bool bIsCrouch)
{
	if (IsLocallyControlled())
	{
		Server_SetCrouch(false);
	}
}

void AWCharacter::HandleSetHideInput(bool bNewHide)
{
	if (IsLocallyControlled())
	{
		Server_SetHide(bNewHide);
	}
}

void AWCharacter::HandleMapInput(bool bIsMap)
{
	// ex: 미니맵 켜기/끄기
}

void AWCharacter::HandleOnGrabInput(bool bIsGrab)
{
	if (IsLocallyControlled())
	{
		GrabComponent->TryGrab();
	}
}

void AWCharacter::HandleOffGrabInput(bool bIsGrab)
{
	GrabComponent->PutGrab();
}

void AWCharacter::HandleExtractInput(bool bIsExtract)
{

	if (!bIsExtract || !IsLocallyControlled()) return;

	FVector Start = Camera->GetComponentLocation();
	FVector End = Start + Camera->GetForwardVector() * 1000;

	DrawDebugLine(GetWorld(), Start, End, FColor::Blue, false, 3.0f, 0, 2.5f);

	FHitResult Hit;
	FCollisionQueryParams Params;
	Params.AddIgnoredActor(this);

	bool bHit = GetWorld()->LineTraceSingleByChannel(Hit, Start, End, ECC_Visibility, Params);


	if (bHit)
	{
		if (AWExtractionButton* Button = Cast<AWExtractionButton>(Hit.GetActor()))
		{
			Button->Server_Interact();
		}
	}
}

void AWCharacter::HandleDeath()
{
	if (!HasAuthority()) return;

	IsDying = true;
	bIsDead = true; //  RepNotify 발동 트리거

	GetMesh()->SetVisibility(false, true);

	GetCharacterMovement()->DisableMovement();

	AController* PC = GetController();
	if (PC)
	{
		//PC->UnPossess();
		PC->SetIgnoreMoveInput(true);
		PC->SetIgnoreLookInput(true);
	}
	Camera->Deactivate();
	DeathCamera->Activate();

	UnPossessed();

	GetCapsuleComponent()->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	if (Head)
	{
		FVector SpawnLocation = GetActorLocation() + FVector(0, 0, 100);
		FActorSpawnParameters Params;
		Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;

		AActor* SpawnedHead = GetWorld()->SpawnActor<AActor>(Head, SpawnLocation, FRotator::ZeroRotator, Params);

		if (AWHead* SpawnHead = Cast<AWHead>(SpawnedHead))
		{
			SpawnHead->DeadPlayerController = GetController();
		}
	}
}

/*-----------------------------------------------------------------------------
						네트워크
-----------------------------------------------------------------------------*/

void AWCharacter::Server_SetRun_Implementation(bool bNewRun)
{
	IsRunning = bNewRun;
	GetCharacterMovement()->MaxWalkSpeed = bNewRun ? 600.f : 300.f;
}

void AWCharacter::Server_SetHide_Implementation(bool bNewHide)
{

	if (IsHiding == bNewHide) return; 

	IsHiding = bNewHide;
	OnRep_IsHiding(); 

	if (IsHiding && IsRunning)
	{
		const FVector ForwardDir = GetActorForwardVector();
		const FVector LaunchVelocity = ForwardDir * 800.f + FVector(0.f, 0.f, 200.f);
		LaunchCharacter(LaunchVelocity, true, true);

		Server_SetRun(false);
		GetCharacterMovement()->MaxWalkSpeed = 10.0f;
	}
}

void AWCharacter::OnRep_IsHiding()
{
	if (IsHiding)
	{
		GetCapsuleComponent()->SetCapsuleHalfHeight(20.0f);
		GetCharacterMovement()->MaxWalkSpeed = 10.0f;
		GetCharacterMovement()->JumpZVelocity = 200.0f;
		GetMesh()->SetRelativeLocation(FVector(0.f, 0.f, -35.f));
	}
	else
	{
		GetCapsuleComponent()->SetCapsuleHalfHeight(88.0f);
		GetCharacterMovement()->MaxWalkSpeed = 300.0f;
		GetCharacterMovement()->JumpZVelocity = 420.0f;
		GetMesh()->SetRelativeLocation(FVector(0.0f, 0.0f, 0.0f));
	}
}

void AWCharacter::Server_SetCrouch_Implementation(bool bNewCrouch)
{
	if (IsCrouching == bNewCrouch) return;

	UE_LOG(LogTemp, Warning, TEXT("[Server] SetCrouch: %s"), bNewCrouch ? TEXT("True") : TEXT("False"));

	IsCrouching = bNewCrouch;
	OnRep_IsCrouching();
}

void AWCharacter::OnRep_IsCrouching()
{
	if (IsCrouching)
	{
		GetCapsuleComponent()->SetCapsuleHalfHeight(45.0f);
		GetCharacterMovement()->MaxWalkSpeed = 100.0f;
		GetCharacterMovement()->JumpZVelocity = 310.0f;
		GetMesh()->SetRelativeLocation(FVector(0.f, 0.f, -20.f));
		//Crouch();
	}
	else
	{
		GetCapsuleComponent()->SetCapsuleHalfHeight(88.0f);
		GetCharacterMovement()->MaxWalkSpeed = 300.0f;
		GetCharacterMovement()->JumpZVelocity = 420.0f;
		GetMesh()->SetRelativeLocation(FVector(0.0f, 0.0f, 0.0f));
		//UnCrouch();
	}
}

void AWCharacter::OnRep_IsDead()
{
	if (bIsDead)
	{
		GetMesh()->SetVisibility(false, true); // Mesh + 자식 숨기기
		
		if (IsLocallyControlled() && DeathCamera && Camera)
		{
			Camera->Deactivate();
			DeathCamera->Activate();
		}
	}
}


void AWCharacter::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(AWCharacter, IsCrouching);
	DOREPLIFETIME(AWCharacter, IsHiding);
	DOREPLIFETIME(AWCharacter, bIsDead);
}

void AWCharacter::OnHitByMonster(float Damage)
{
	if (!IsLocallyControlled()) return;

	if (PlayerStat)
	{
		PlayerStat->DecreaseHP(Damage);

		if (PlayerStat->CurStat.CurHP <= 0)
		{
			UE_LOG(LogTemp, Warning, TEXT("Player Dead"));
			HandleDeath();
		}
	}
}

void AWCharacter::OnHitByFall(float Damage)
{
	if (!IsLocallyControlled()) return;

	if (PlayerStat)
	{
		PlayerStat->DecreaseHP(Damage);

		if (PlayerStat->CurStat.CurHP <= 0)
		{
			UE_LOG(LogTemp, Warning, TEXT("Player died from falling."));
			HandleDeath();
		}
	}
}




void AWCharacter::OnRep_PlayerState()
{
	Super::OnRep_PlayerState();

	PlayerStat = GetPlayerState<AWPlayerState>();
	if (GrabComponent)
	{
		GrabComponent->InitStatFromCharacter(this);
	}
}
void AWCharacter::PossessedBy(AController* NewController)
{
    Super::PossessedBy(NewController);

    PlayerStat = GetPlayerState<AWPlayerState>();
    if (GrabComponent)
    {
        GrabComponent->InitStatFromCharacter(this);
    }
}