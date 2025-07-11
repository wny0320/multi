// Fill out your copyright notice in the Description page of Project Settings.


#include "WPlayerController.h"
#include "InputMappingContext.h"
#include "InputAction.h"
#include "WCharacter.h"
#include "WGrabComponent.h"


void AWPlayerController::BeginPlay()
{
	Super::BeginPlay();

	if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer()))
	{
		Subsystem->AddMappingContext(IMC_Default, 0);
	}
	if (WidgetClass != nullptr && IsLocalController())
	{
		/*WidgetInstance = CreateWidget(this, WidgetClass);
		WidgetInstance->AddToViewport();

		if (AWPlayerState* PS = GetPlayerState<AWPlayerState>())
		{
			PS->MainWidgetRef = WidgetInstance;
		}*/
		UWMainWidget* MainWidget = CreateWidget<UWMainWidget>(this, WidgetClass);
		if (MainWidget)
		{
			MainWidget->AddToViewport();

			WidgetInstance = MainWidget; // 기존 UUserWidget 포인터도 저장하고 싶다면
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

	if (AWCharacter* Char = Cast<AWCharacter>(GetPawn()))
	{
		Char->HandleOnGrabInput(true);
	}

	if (IsLocalController())
	{
		ServerHandleOnGrabInput(true);
	}
}

void AWPlayerController::OffGrab(const FInputActionValue& Value)
{

	if (AWCharacter* Char = Cast<AWCharacter>(GetPawn()))
	{
		Char->HandleOffGrabInput(false);
	}
	if (IsLocalController())
	{
		ServerHandleOffGrabInput(false);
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