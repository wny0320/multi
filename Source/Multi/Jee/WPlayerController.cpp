// Fill out your copyright notice in the Description page of Project Settings.


#include "WPlayerController.h"
#include "InputMappingContext.h"
#include "InputAction.h"
#include "WCharacter.h"
#include "WGameState.h"
#include "EngineUtils.h"
#include "WPushableComponent.h"
#include "WGrabComponent.h"
#include "../Kang/DialogManagerGISubsystem.h"


void AWPlayerController::BeginPlay()
{
	Super::BeginPlay();

	if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer()))
	{
		Subsystem->AddMappingContext(IMC_Default, 0);
	}
	if (WidgetClass != nullptr && IsLocalController())
	{
		UWMainWidget* MainWidget = CreateWidget<UWMainWidget>(this, WidgetClass);
		if (MainWidget)
		{
			MainWidget->AddToViewport();

			WidgetInstance = MainWidget;

			if (AWPlayerState* PS = GetPlayerState<AWPlayerState>())
			{
				PS->MainWidgetRef = MainWidget;
			}
		}
	}
}

void AWPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();

	if (UEnhancedInputComponent* UEIC = Cast<UEnhancedInputComponent>(InputComponent))
	{
		UEIC->BindAction(IA_Move, ETriggerEvent::Triggered, this, &AWPlayerController::Move);
		UEIC->BindAction(IA_Run, ETriggerEvent::Started, this, &AWPlayerController::RunPressed);
		UEIC->BindAction(IA_Run, ETriggerEvent::Completed, this, &AWPlayerController::RunReleased);
		UEIC->BindAction(IA_Jump, ETriggerEvent::Started, this, &AWPlayerController::Jump);
		UEIC->BindAction(IA_Look, ETriggerEvent::Triggered, this, &AWPlayerController::Look);
		UEIC->BindAction(IA_Crouch, ETriggerEvent::Started, this, &AWPlayerController::OnCrouch);
		UEIC->BindAction(IA_Crouch, ETriggerEvent::Completed, this, &AWPlayerController::OffCrouch);
		UEIC->BindAction(IA_Hide, ETriggerEvent::Started, this, &AWPlayerController::Hide);
		UEIC->BindAction(IA_Map, ETriggerEvent::Started, this, &AWPlayerController::Map);
		UEIC->BindAction(IA_Grab, ETriggerEvent::Started, this, &AWPlayerController::OnGrab);
		UEIC->BindAction(IA_Grab, ETriggerEvent::Completed, this, &AWPlayerController::OffGrab);
		//UEIC->BindAction(IA_Extract, ETriggerEvent::Started, this, &AWPlayerController::Extract);
		UEIC->BindAction(IA_CatchRanget, ETriggerEvent::Triggered, this, &AWPlayerController::AdjustCatchRange);
		UEIC->BindAction(IA_ChangeView, ETriggerEvent::Triggered, this, &AWPlayerController::ChangeView);
		UEIC->BindAction(IA_Light, ETriggerEvent::Started, this, &AWPlayerController::FlashLight);
	}
}

//--------------------------------------------------------------------------------
void AWPlayerController::Move(const FInputActionValue& Value)
{
	const FVector2D Input = Value.Get<FVector2D>();

	if (AWCharacter* Char = Cast<AWCharacter>(GetPawn()))
	{
		Char->HandleMoveInput(Input);
	}
}
//--------------------------------------------------------------------------------
void AWPlayerController::Jump(const FInputActionValue& Value)
{
	const bool bIsJump = Value.Get<bool>();
	if (AWCharacter* Char = Cast<AWCharacter>(GetPawn()))
	{
		Char->HandleJumpInput(true);
	}
}
//--------------------------------------------------------------------------------


void AWPlayerController::RunPressed(const FInputActionValue& Value)
{
	if (AWCharacter* Char = Cast<AWCharacter>(GetPawn()))
	{
		Char->HandleSetRunInput(true);
	}
}

void AWPlayerController::RunReleased(const FInputActionValue& Value)
{
	if (AWCharacter* Char = Cast<AWCharacter>(GetPawn()))
	{
		Char->HandleSetRunInput(false);
	}
}

//--------------------------------------------------------------------------------
void AWPlayerController::Look(const FInputActionValue& Value)
{
	const FVector2D LookInput = Value.Get<FVector2D>();

	AddYawInput(LookInput.X * 0.5f);
	AddPitchInput(LookInput.Y * 0.5f);
}
//--------------------------------------------------------------------------------
void AWPlayerController::OnCrouch(const FInputActionValue& Value)
{
	const bool bIsPressed = Value.Get<bool>();

	if (AWCharacter* Char = Cast<AWCharacter>(GetPawn()))
	{
		Char->HandleOnCrouchInput(bIsPressed);

		if (IsLocalController())
		{
			ServerHandleOnCrouchInput_Implementation();
		}
	}
}
void AWPlayerController::OffCrouch(const FInputActionValue& Value)
{
	const bool bIsReleased = Value.Get<bool>();

	if (AWCharacter* Char = Cast<AWCharacter>(GetPawn()))
	{
		Char->HandleOffCrouchInput(bIsReleased);

		if (IsLocalController())
		{
			ServerHandleOffCrouchInput_Implementation();
		}
	}
}
//--------------------------------------------------------------------------------
void AWPlayerController::Hide(const FInputActionValue& Value)
{

	if (AWCharacter* WCharacter = Cast<AWCharacter>(GetPawn()))
	{
		bool bNewHide = !WCharacter->IsHiding;
		WCharacter->HandleSetHideInput(bNewHide);
	}
}
//--------------------------------------------------------------------------------
void AWPlayerController::Map(const FInputActionValue& Value)
{
	const bool bIsMap = Value.Get<bool>();

	if (AWCharacter* Char = Cast<AWCharacter>(GetPawn()))
	{
		Char->HandleMapInput(bIsMap);
	}
}
//--------------------------------------------------------------------------------
void AWPlayerController::OnGrab(const FInputActionValue& Value)
{
	if (!IsLocalController()) return;

	ACharacter* Char = GetCharacter();
	if (!Char) return;

	UCameraComponent* Camera = Char->FindComponentByClass<UCameraComponent>();
	if (!Camera) return;

	FVector Start = Camera->GetComponentLocation();
	FVector End = Start + Camera->GetForwardVector() * 500.f;

	FHitResult Hit;
	FCollisionQueryParams Params;
	Params.AddIgnoredActor(this);

	if (GetWorld()->LineTraceSingleByChannel(Hit, Start, End, ECC_Visibility, Params))
	{
		AActor* HitActor = Hit.GetActor();
		UE_LOG(LogTemp, Warning, TEXT("HitActor: %s"), *HitActor->GetName());
		if (HitActor && HitActor->GetClass()->ImplementsInterface(UWInterface::StaticClass()))
		{
			UE_LOG(LogTemp, Warning, TEXT("HitActor implements IWInterface"));
			IWInterface::Execute_OnLeftMouseClick(HitActor, Char);

			FVector TargetLocation = Char->GetActorLocation();
			RequestPushCart(HitActor, TargetLocation);
		}
	}
}

void AWPlayerController::OffGrab(const FInputActionValue& Value)
{

	if (!IsLocalController()) return;

	ACharacter* Char = GetCharacter();
	if (!Char) return;

	if (UWGrabComponent* GrabComp = Char->FindComponentByClass<UWGrabComponent>())
	{
		if (GrabComp->IsGrabbing())  // bIsGrabbing 확인용 함수 따로 만들면 좋음
		{
			UE_LOG(LogTemp, Warning, TEXT("[Controller] 직접 GrabComponent 해제 시도"));
			GrabComp->PutGrab();
		}
	}

	UCameraComponent* Camera = Char->FindComponentByClass<UCameraComponent>();
	if (!Camera) return;

	FVector Start = Camera->GetComponentLocation();
	FVector End = Start + Camera->GetForwardVector() * 500.f;

	FHitResult Hit;
	FCollisionQueryParams Params;
	Params.AddIgnoredActor(this);

	if (GetWorld()->LineTraceSingleByChannel(Hit, Start, End, ECC_Visibility, Params))
	{
		AActor* HitActor = Hit.GetActor();
		if (HitActor && HitActor->GetClass()->ImplementsInterface(UWInterface::StaticClass()))
		{
			// 인터페이스 이벤트 실행
			IWInterface::Execute_OffLeftMouseClick(HitActor, Char);
		}
	}

}

//--------------------------------------------------------------------------------
void AWPlayerController::Extract(const FInputActionValue& Value)
{
	if (AWCharacter* Char = Cast<AWCharacter>(GetPawn()))
	{
		Char->HandleExtractInput(true);
	}
}

void AWPlayerController::ChangeView(const FInputActionValue& Value)
{
	if (GetPawn())
	{
		return;
	}
	AWCharacter* SelfChar = Cast<AWCharacter>(GetPawn());
	UE_LOG(LogTemp, Warning, TEXT("Pressed Z ! "));
	AlivePlayers.Empty();

	if (SelfChar && !SelfChar->bIsDead)
	{
		UE_LOG(LogTemp, Warning, TEXT("You are alive, Can't Changeview"));
		return;
	}

	// 생존한 character 수집
	for (TActorIterator<AWCharacter> It(GetWorld()); It; ++It)
	{
		if (AWCharacter* Char = Cast<AWCharacter>(*It))
		{
			if (!Char->bIsDead)
			{
				AlivePlayers.Add(Char);
			}
		}
	}
	if (AlivePlayers.Num() == 0) return;

	CurrentSpectateIndex = (CurrentSpectateIndex + 1) % AlivePlayers.Num();
	ACharacter* Target = AlivePlayers[CurrentSpectateIndex];

	if (IsLocalController())
	{
		SetViewTargetWithBlend(Target, 0.5f);
	}
}

void AWPlayerController::FlashLight(const FInputActionValue& Value)
{
	if (AWCharacter* WCharacter = Cast<AWCharacter>(GetPawn()))
	{
		bool bNewTurnLight = !WCharacter->IsHiding;
		WCharacter->HandleSetFlashLightInput(bNewTurnLight);
	}
}

void AWPlayerController::SetDeathInputMode()
{
	if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer()))
	{
		Subsystem->ClearAllMappings();
		if (IMC_Death)
		{
			Subsystem->AddMappingContext(IMC_Death, 0);
			UE_LOG(LogTemp, Warning, TEXT("IMC_Death applied to PlayerController %s"), *GetName());
		}
		else
		{
			UE_LOG(LogTemp, Error, TEXT("IMC_Death is nullptr on %s"), *GetName());
		}
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("Subsystem not found on %s"), *GetName());
	}
}

void AWPlayerController::SetDefaultInputMode()
{
	if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer()))
	{
		Subsystem->ClearAllMappings();
		if (IMC_Default)
		{
			Subsystem->AddMappingContext(IMC_Default, 0);
			UE_LOG(LogTemp, Warning, TEXT("IMC_Default applied to PlayerController %s"), *GetName());
		}
		else
		{
			UE_LOG(LogTemp, Error, TEXT("IMC_Default is nullptr on %s"), *GetName());
		}
	}
}




//--------------------------------------------------------------------------------

void AWPlayerController::AdjustCatchRange(const FInputActionValue& Value)
{
	float ScrollDelta = Value.Get<float>();
	if (ScrollDelta == 0.0f) return;

	if (AWCharacter* Char = Cast<AWCharacter>(GetPawn()))
	{
		if (AWPlayerState* PS = Char->GetPlayerState<AWPlayerState>())
		{
			if (IsLocalController())
			{
				PS->Server_AdjustCatchRange(ScrollDelta);
			}
		}
	}
}

void AWPlayerController::RequestPushCart(AActor* Cart, const FVector& TargetLocation)
{
	Server_RequestPushCart(Cart, TargetLocation);
}

void AWPlayerController::Server_RequestPushCart_Implementation(AActor* CartActor, const FVector& TargetLocation)
{
	if (!CartActor) return;

	if (UWPushableComponent* PushComp = CartActor->FindComponentByClass<UWPushableComponent>())
	{
		PushComp->BeginPush(TargetLocation);
	}
}

//--------------------------------------------------------------------------------

void AWPlayerController::ServerHandleOnCrouchInput_Implementation()
{

}
void AWPlayerController::ServerHandleOffCrouchInput_Implementation()
{

}

void AWPlayerController::ServerHandleOnGrabInput_Implementation(bool SIsGrab)
{

	if (AWCharacter* Char = Cast<AWCharacter>(GetPawn()))
	{
		if (SIsGrab == true)
		{
			Char->HandleOnGrabInput(SIsGrab);
		}
	}
}
void AWPlayerController::ServerHandleOffGrabInput_Implementation(bool SIsGrab)
{
	if (AWCharacter* Char = Cast<AWCharacter>(GetPawn()))
	{
		if (SIsGrab == false)
		{
			Char->HandleOffGrabInput(SIsGrab);
		}
	}
}

void AWPlayerController::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);

	SetupMainWidgetToPlayerState();
}

void AWPlayerController::OnRep_PlayerState()
{
	Super::OnRep_PlayerState();

	SetupMainWidgetToPlayerState();
}

void AWPlayerController::SetupMainWidgetToPlayerState()
{
	if (!WidgetInstance)
	{
		UE_LOG(LogTemp, Warning, TEXT("[Client] WidgetInstance not ready yet"));
		return;
	}

	if (AWPlayerState* PS = GetPlayerState<AWPlayerState>())
	{
		PS->MainWidgetRef = Cast<UWMainWidget>(WidgetInstance);
		UE_LOG(LogTemp, Warning, TEXT("[Client] MainWidgetRef successfully set in SetupMainWidgetToPlayerState"));
	}
}

void AWPlayerController::UpdateLevelMoneyUI()
{
	if (!IsLocalController() || !WidgetInstance) return;
	if (UWMainWidget* MainWidget = Cast<UWMainWidget>(WidgetInstance))
	{
		if (AWGameState* GS = GetWorld()->GetGameState<AWGameState>())
		{
			if (MainWidget->LevelMoneyWidgetInstance)
			{
				MainWidget->LevelMoneyWidgetInstance->SetCurLevelMoney(GS->CurMoney);
				MainWidget->LevelMoneyWidgetInstance->SetMaxLevelMoney(GS->Money);
			}
		}
	}
}

void AWPlayerController::UpdatePlayerMoneyUI()
{
	if (!IsLocalController() || !WidgetInstance) return;
	if (UWMainWidget* MainWidget = Cast<UWMainWidget>(WidgetInstance))
	{
		if (UWGameInstance* GI = GetWorld()->GetGameInstance<UWGameInstance>())
		{
			if (MainWidget->LevelMoneyWidgetInstance)
			{
				MainWidget->PlayerMoneyWidgetInstance->SetPlayerMoney(GI->PlayerMoney);
			}
		}
	}
}

void AWPlayerController::Client_UpdateLevelMoneyUI_Implementation()
{
	if (!WidgetInstance)
	{
		// 아직 위젯이 없으면 다음 Tick에 다시 시도
		GetWorld()->GetTimerManager().SetTimerForNextTick(this, &AWPlayerController::Client_UpdateLevelMoneyUI);
		return;
	}

	UpdateLevelMoneyUI();
}

bool AWPlayerController::C2S_Request_Validate(FText const&)
{
	return true;
}

void AWPlayerController::C2S_Request_Implementation(FText const& Message)
{
	
	int32 PlayerId = PlayerState->GetPlayerId();

	UDialogManagerGISubsystem* DialogMgr = GetGameInstance()->GetSubsystem<UDialogManagerGISubsystem>();
	if (DialogMgr)
	{
		DialogMgr->RecvMessage(Message, PlayerId, this);
	}
}

void AWPlayerController::S2C_Request_Implementation(FText const& Message)
{
	if (ChatWidgetObject)
	{
		ChatWidgetObject->StartTypingEffect(Message.ToString());
	}
}